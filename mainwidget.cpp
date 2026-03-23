#include "mainwidget.h"
#include "ui_mainwidget.h"
#include "CalXLSX.h"
#include "enterwidget.h"
#include "reportwidget.h"

#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QtCharts/QChart>

// ── 进度辅助宏（更新 loadingWidget 并强制处理事件） ──
#define LOADING_PROGRESS(pct, msg)              \
    if (loadingWidget) {                        \
        loadingWidget->setProgress(pct, msg);   \
        QApplication::processEvents();          \
    }

MainWidget::MainWidget(EnterWidget* enterWidget, QWidget *parent)
    : QWidget(parent), enterWidPtr(enterWidget)
    , ui(new Ui::MainWidget)
{
    // ① 第一件事：显示加载窗口
    loadingWidget = new LoadingWidget(nullptr);
    loadingWidget->show();
    LOADING_PROGRESS(1, "正在初始化界面...");

    // ② UI 骨架
    ui->setupUi(this);
    LOADING_PROGRESS(4, "正在初始化图表区域...");

    initRightTop();
    LOADING_PROGRESS(6, "正在打开数据文件...");

    // ③ 重量级加载（CalXLSX 构建 + 表格填充），内部持续更新 loadingWidget
    initXLSX(enterWidPtr);

    // ④ 完成
    LOADING_PROGRESS(100, "加载完成！");

    resize(1100, 860);

    // 延迟 300ms 关闭加载窗口，让用户看到 100%
    QTimer::singleShot(300, this, [this]() {
        if (loadingWidget) {
            loadingWidget->close();
            loadingWidget->deleteLater();
            loadingWidget = nullptr;
        }
    });
}

MainWidget::~MainWidget()
{
    delete ui;
}

// ─────────────────────────────────────────────────────────────────────────────
// 初始化图表区域（插入到 widget_rightTop 布局最末项）
// ─────────────────────────────────────────────────────────────────────────────
void MainWidget::initRightTop()
{
    // 创建图表容器（内含 3 个 QChartView，动态构建）
    chartsContainer = new QWidget();
    chartsLayout    = new QVBoxLayout(chartsContainer);
    chartsLayout->setContentsMargins(0, 0, 0, 0);
    chartsLayout->setSpacing(8);

    graphicsScrollArea = new QScrollArea();
    graphicsScrollArea->setVisible(false);
    graphicsScrollArea->setWidgetResizable(true);
    graphicsScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    graphicsScrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    graphicsScrollArea->setWidget(chartsContainer);
    graphicsScrollArea->setMinimumHeight(350);

    // 将图表滚动区插入到 widget_rightTop 的末尾
    ui->verticalLayout_rightTop->addWidget(graphicsScrollArea);

    // 按钮连接
    connect(ui->showChartBtn,  &QPushButton::clicked, this, &MainWidget::showChart);
    connect(ui->hideChartBtn,  &QPushButton::clicked, this, &MainWidget::hideChart);
    connect(ui->btnReport,     &QPushButton::clicked, this, &MainWidget::on_btnReport_clicked);
}

// ─────────────────────────────────────────────────────────────────────────────
// 初始化 CalXLSX 并填充数据表格
// ─────────────────────────────────────────────────────────────────────────────
void MainWidget::initXLSX(EnterWidget* enterWid)
{
    QString fileName = enterWid->getFileName();

    // 配置键 = 文件名（含扩展名），用于匹配"同名表格"
    m_settingsKey = QFileInfo(fileName).fileName();

    // CalXLSX 构造阶段：进度 6% → 20%
    auto constructFn = [this](int pct, const QString& msg) {
        int overall = 6 + static_cast<int>(14.0 * pct / 100.0);
        LOADING_PROGRESS(overall, msg);
    };

    calXLSXInstance = new CalXLSX(fileName, this, constructFn);

    // 表格填充阶段：进度 20% → 95%
    populateDataTable();

    // 加载上次保存的参数（若存在）
    loadSavedData();
}

// ─────────────────────────────────────────────────────────────────────────────
// 填充原始数据表格（进度 20% → 95%）
// ─────────────────────────────────────────────────────────────────────────────
void MainWidget::populateDataTable()
{
    if (!calXLSXInstance) return;

    LOADING_PROGRESS(20, "正在读取列标题...");
    QStringList headers = calXLSXInstance->getHeaderRow();
    if (headers.isEmpty()) return;

    LOADING_PROGRESS(22, "正在读取原始数据...");

    // getAllTableData 内部按"已读单元格/总单元格"回调 pct 0-100
    // 映射到整体进度 22% → 90%
    auto tableFn = [this](int pct) {
        int overall = 22 + static_cast<int>(68.0 * pct / 100.0);
        LOADING_PROGRESS(overall,
            QString("正在读取数据... %1%").arg(pct));
    };

    QVector<QStringList> tableData =
        calXLSXInstance->getAllTableData(2000, tableFn);

    LOADING_PROGRESS(92, "正在渲染数据表格...");

    ui->tableWidget_data->clear();
    ui->tableWidget_data->setColumnCount(headers.size());
    ui->tableWidget_data->setRowCount(tableData.size());
    ui->tableWidget_data->setHorizontalHeaderLabels(headers);
    ui->tableWidget_data->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Interactive);
    ui->tableWidget_data->verticalHeader()->setDefaultSectionSize(20);
    ui->tableWidget_data->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // 批量填充（先禁用排序和更新，加快速度）
    ui->tableWidget_data->setSortingEnabled(false);
    ui->tableWidget_data->setUpdatesEnabled(false);

    for (int row = 0; row < tableData.size(); ++row) {
        const QStringList& rowData = tableData[row];
        for (int col = 0; col < rowData.size() && col < headers.size(); ++col) {
            ui->tableWidget_data->setItem(
                row, col, new QTableWidgetItem(rowData[col]));
        }
    }

    ui->tableWidget_data->setUpdatesEnabled(true);
    ui->tableWidget_data->setSortingEnabled(false); // 保持禁用，数据量大时排序很慢

    LOADING_PROGRESS(96, "数据表格就绪");
}

// ─────────────────────────────────────────────────────────────────────────────
// 图表生成
// ─────────────────────────────────────────────────────────────────────────────

// 辅助：将数据降采样到 maxPoints 个点
static QVector<double> downsample(const QVector<double>& src, int maxPoints)
{
    if (src.size() <= maxPoints) return src;
    QVector<double> out;
    out.reserve(maxPoints);
    double step = static_cast<double>(src.size() - 1) / (maxPoints - 1);
    for (int i = 0; i < maxPoints; ++i)
        out << src[static_cast<int>(qRound(i * step))];
    return out;
}

QChartView* MainWidget::buildTempChart()
{
    if (!calXLSXInstance) return nullptr;

    QVector<double> times = calXLSXInstance->getTimeSeriesSeconds();
    if (times.isEmpty()) return nullptr;

    QChart* chart = new QChart();
    chart->setTitle("温度 - 时间曲线");
    chart->legend()->setVisible(true);

    // 对每个已输入的热电偶通道绘制一条折线
    for (int i = 0; i < thermocoupleWidgets.size(); ++i) {
        // 找到该 container 内的 QLineEdit，读取通道号
        QLineEdit* le = thermocoupleWidgets[i]->findChild<QLineEdit*>();
        if (!le || le->text().isEmpty()) continue;
        QString tcName = "TC " + le->text().trimmed();
        QVector<double> temps = calXLSXInstance->getColumnDataByName(tcName);
        if (temps.isEmpty()) continue;

        int n = qMin(times.size(), temps.size());
        QVector<double> t = downsample(times.mid(0, n), 500);
        QVector<double> v = downsample(temps.mid(0, n), 500);

        QLineSeries* series = new QLineSeries();
        series->setName(tcName);
        for (int j = 0; j < t.size(); ++j)
            series->append(t[j], v[j]);
        chart->addSeries(series);
    }

    if (chart->series().isEmpty()) {
        delete chart;
        return nullptr;
    }

    QValueAxis* axisX = new QValueAxis();
    axisX->setTitleText("时间 (s)");
    axisX->setTickCount(10);
    chart->addAxis(axisX, Qt::AlignBottom);

    QValueAxis* axisY = new QValueAxis();
    axisY->setTitleText("温度 (°C)");
    axisY->setTickCount(8);
    chart->addAxis(axisY, Qt::AlignLeft);

    for (auto* s : chart->series()) {
        s->attachAxis(axisX);
        s->attachAxis(axisY);
    }

    QChartView* view = new QChartView(chart);
    view->setRenderHint(QPainter::Antialiasing);
    view->setMinimumHeight(300);
    return view;
}

QChartView* MainWidget::buildPressureChart()
{
    if (!calXLSXInstance) return nullptr;

    QVector<double> times = calXLSXInstance->getTimeSeriesSeconds();
    if (times.isEmpty()) return nullptr;

    QString vlName = "VL " + QString::number(VPipeNum);
    QVector<double> pressures = calXLSXInstance->getColumnDataByName(vlName);
    if (pressures.isEmpty()) return nullptr;

    int n = qMin(times.size(), pressures.size());
    QVector<double> t = downsample(times.mid(0, n), 500);
    QVector<double> p = downsample(pressures.mid(0, n), 500);

    QLineSeries* series = new QLineSeries();
    series->setName(vlName);
    for (int j = 0; j < t.size(); ++j)
        series->append(t[j], p[j]);

    QChart* chart = new QChart();
    chart->setTitle("压力 - 时间曲线");
    chart->addSeries(series);

    QValueAxis* axisX = new QValueAxis();
    axisX->setTitleText("时间 (s)");
    axisX->setTickCount(10);
    chart->addAxis(axisX, Qt::AlignBottom);

    QValueAxis* axisY = new QValueAxis();
    axisY->setTitleText("压力 (kPa)");
    axisY->setTickCount(8);
    chart->addAxis(axisY, Qt::AlignLeft);

    series->attachAxis(axisX);
    series->attachAxis(axisY);

    QChartView* view = new QChartView(chart);
    view->setRenderHint(QPainter::Antialiasing);
    view->setMinimumHeight(300);
    return view;
}

QChartView* MainWidget::buildCombinedChart()
{
    if (!calXLSXInstance) return nullptr;

    QVector<double> times = calXLSXInstance->getTimeSeriesSeconds();
    if (times.isEmpty()) return nullptr;

    QChart* chart = new QChart();
    chart->setTitle("温度/压力 - 时间曲线（合并）");
    chart->legend()->setVisible(true);

    QValueAxis* axisX = new QValueAxis();
    axisX->setTitleText("时间 (s)");
    axisX->setTickCount(10);
    chart->addAxis(axisX, Qt::AlignBottom);

    QValueAxis* axisTmp = new QValueAxis();
    axisTmp->setTitleText("温度 (°C)");
    axisTmp->setTickCount(8);
    chart->addAxis(axisTmp, Qt::AlignLeft);

    QValueAxis* axisP = new QValueAxis();
    axisP->setTitleText("压力 (kPa)");
    axisP->setTickCount(8);
    chart->addAxis(axisP, Qt::AlignRight);

    // 温度线
    for (int i = 0; i < thermocoupleWidgets.size(); ++i) {
        QLineEdit* le = thermocoupleWidgets[i]->findChild<QLineEdit*>();
        if (!le || le->text().isEmpty()) continue;
        QString tcName = "TC " + le->text().trimmed();
        QVector<double> temps = calXLSXInstance->getColumnDataByName(tcName);
        if (temps.isEmpty()) continue;
        int n = qMin(times.size(), temps.size());
        QVector<double> t = downsample(times.mid(0, n), 500);
        QVector<double> v = downsample(temps.mid(0, n), 500);
        QLineSeries* series = new QLineSeries();
        series->setName(tcName);
        for (int j = 0; j < t.size(); ++j) series->append(t[j], v[j]);
        chart->addSeries(series);
        series->attachAxis(axisX);
        series->attachAxis(axisTmp);
    }

    // 压力线
    if (VPipeNum > 0) {
        QString vlName = "VL " + QString::number(VPipeNum);
        QVector<double> pressures = calXLSXInstance->getColumnDataByName(vlName);
        if (!pressures.isEmpty()) {
            int n = qMin(times.size(), pressures.size());
            QVector<double> t = downsample(times.mid(0, n), 500);
            QVector<double> p = downsample(pressures.mid(0, n), 500);
            QLineSeries* series = new QLineSeries();
            series->setName(vlName);
            QPen pen(Qt::red);
            pen.setWidth(2);
            series->setPen(pen);
            for (int j = 0; j < t.size(); ++j) series->append(t[j], p[j]);
            chart->addSeries(series);
            series->attachAxis(axisX);
            series->attachAxis(axisP);
        }
    }

    if (chart->series().isEmpty()) { delete chart; return nullptr; }

    QChartView* view = new QChartView(chart);
    view->setRenderHint(QPainter::Antialiasing);
    view->setMinimumHeight(300);
    return view;
}

void MainWidget::showChart()
{
    if (!calXLSXInstance) {
        QMessageBox::warning(this, "提示", "请先导入Excel文件并输入热电偶通道号");
        return;
    }

    // 清除旧图表
    while (chartsLayout->count() > 0) {
        QLayoutItem* item = chartsLayout->takeAt(0);
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }

    bool hasAny = false;
    if (QChartView* cv = buildTempChart()) {
        chartsLayout->addWidget(new QLabel("<b>① 温度 - 时间曲线</b>"));
        chartsLayout->addWidget(cv);
        hasAny = true;
    }
    if (QChartView* cv = buildPressureChart()) {
        chartsLayout->addWidget(new QLabel("<b>② 压力 - 时间曲线</b>"));
        chartsLayout->addWidget(cv);
        hasAny = true;
    }
    if (QChartView* cv = buildCombinedChart()) {
        chartsLayout->addWidget(new QLabel("<b>③ 温度/压力合并曲线</b>"));
        chartsLayout->addWidget(cv);
        hasAny = true;
    }

    if (!hasAny) {
        QMessageBox::warning(this, "提示",
            "暂无可绘制的图表数据。\n请确认已输入热电偶通道号及真空管道号，并按回车确认。");
        return;
    }

    graphicsScrollArea->setVisible(true);
}

void MainWidget::hideChart()
{
    graphicsScrollArea->setVisible(false);
}

// ─────────────────────────────────────────────────────────────────────────────
// 报表按钮
// ─────────────────────────────────────────────────────────────────────────────
void MainWidget::on_btnReport_clicked()
{
    if (!reportWidget) {
        reportWidget = new ReportWidget(this);
    }
    reportWidget->show();
    reportWidget->raise();
    reportWidget->activateWindow();
}

// ─────────────────────────────────────────────────────────────────────────────
// 系统按钮
// ─────────────────────────────────────────────────────────────────────────────
void MainWidget::on_btnQuit_clicked()
{
    QApplication::quit();
}

void MainWidget::on_btnSelect_clicked()
{
    close();
    enterWidPtr->show();
}

// ─────────────────────────────────────────────────────────────────────────────
// 热电偶管理
// ─────────────────────────────────────────────────────────────────────────────
int MainWidget::saveThermocoupleData()
{
    QLineEdit* lineEdit = qobject_cast<QLineEdit*>(sender());
    if (lineEdit) {
        QString thisObjectName = lineEdit->objectName();
        if (thisObjectName.startsWith(QString("lineEdit_thermocouple_%1").arg(thermocoupleCount))) {
            thermocoupleNum = lineEdit->text();
            QString objectName = lineEdit->objectName();
            int tcNum = objectName.split("_").last().toInt();
            emit thermocoupleUpdated(tcNum, thermocoupleNum);
            return lineEdit->text().toInt();
        }
    }
    return -1;
}

int MainWidget::getThermocoupleNum()
{
    return thermocoupleNum.toInt();
}

int MainWidget::getThermocoupleNumToXlsx(const int& num)
{
    qDebug() << "已选择的热电偶通道号:" << num;
    return num;
}

void MainWidget::on_btnAddThermocouple_clicked()
{
    thermocoupleCount++;

    QWidget* container = new QWidget(ui->widget_editThermocouple);
    QHBoxLayout* layout = new QHBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(2);

    QLabel* label = new QLabel(QString("热电偶%1").arg(thermocoupleCount), container);
    label->setMinimumSize(50, 24);
    label->setMaximumSize(55, 24);

    lineEdit_ThermocoupleNum = new QLineEdit(container);
    lineEdit_ThermocoupleNum->setMinimumSize(30, 24);
    lineEdit_ThermocoupleNum->setMaximumSize(35, 24);
    lineEdit_ThermocoupleNum->setObjectName(
        QString("lineEdit_thermocouple_%1").arg(thermocoupleCount));

    connect(lineEdit_ThermocoupleNum, &QLineEdit::editingFinished,
            this, &MainWidget::saveThermocoupleData);
    connect(lineEdit_ThermocoupleNum, &QLineEdit::returnPressed, this, [=]() {
        if (calXLSXInstance) calXLSXInstance->listListData(this);
    });

    layout->addWidget(label);
    layout->addWidget(lineEdit_ThermocoupleNum);

    ui->hLayout_newThermocouple->addWidget(container);
    thermocoupleWidgets.append(container);
}

void MainWidget::on_btnRemoveThermocouple_clicked()
{
    if (!thermocoupleWidgets.isEmpty()) {
        QWidget* container = thermocoupleWidgets.takeLast();
        ui->hLayout_newThermocouple->removeWidget(container);
        container->deleteLater();
        thermocoupleCount--;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// 真空管道号
// ─────────────────────────────────────────────────────────────────────────────
void MainWidget::on_lineEdit_VPipeNum_returnPressed()
{
    VPipeNum = ui->lineEdit_VPipeNum->text().toInt();
    qDebug() << "真空管道号:" << VPipeNum;
    if (calXLSXInstance) calXLSXInstance->selectVPipe(VPipeNum);
}

// ─────────────────────────────────────────────────────────────────────────────
// 参数比较
// ─────────────────────────────────────────────────────────────────────────────
void MainWidget::compareEndTmp()
{
    double maxEndTmp = ui->lineEdit_endTempMax->text().toDouble();
    if (calXLSXInstance->endTemp <= maxEndTmp)
        qDebug() << "结束温度合格";
    else
        qDebug() << "结束温度不合格";
}

void MainWidget::compareStandardPressure()
{
    double maxStandardPressure = ui->lineEdit_StandardPressure->text().toDouble();
    if (calXLSXInstance->standardPressure <= maxStandardPressure)
        qDebug() << "升温前袋内压标准合格";
    else
        qDebug() << "升温前袋内压标准不合格";
}

void MainWidget::on_lineEdit_endTempMax_returnPressed()
{
    if (thermocoupleCount != 0 && calXLSXInstance) compareEndTmp();
}

void MainWidget::on_lineEdit_StandardPressure_returnPressed()
{
    if (!ui->lineEdit_StandardPressure->text().isEmpty() && calXLSXInstance)
        compareStandardPressure();
}

// ─────────────────────────────────────────────────────────────────────────────
// 升温段
// ─────────────────────────────────────────────────────────────────────────────
void MainWidget::on_btnAddRisenTmp_clicked()
{
    risenTmpCount++;

    QWidget* container = new QWidget(ui->scrollAreaWidgetContents);
    QVBoxLayout* layout = new QVBoxLayout(container);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(8);

    QLabel* label = new QLabel(QString("%1段").arg(risenTmpCount), container);
    label->setStyleSheet("font-weight:bold;");
    layout->addWidget(label);

    auto makeRow = [&](const QString& lbl1, QLineEdit*& le1,
                       const QString& lbl2, QLineEdit*& le2) {
        QWidget* row = new QWidget(container);
        QHBoxLayout* rl = new QHBoxLayout(row);
        rl->setContentsMargins(0,0,0,0); rl->setSpacing(8);

        QWidget* w1 = new QWidget(row); QVBoxLayout* vl1 = new QVBoxLayout(w1);
        vl1->setContentsMargins(0,0,0,0); vl1->setSpacing(4);
        vl1->addWidget(new QLabel(lbl1, w1));
        le1 = new QLineEdit(w1); le1->setPlaceholderText("输入值");
        vl1->addWidget(le1);

        QWidget* w2 = new QWidget(row); QVBoxLayout* vl2 = new QVBoxLayout(w2);
        vl2->setContentsMargins(0,0,0,0); vl2->setSpacing(4);
        vl2->addWidget(new QLabel(lbl2, w2));
        le2 = new QLineEdit(w2); le2->setPlaceholderText("输入值");
        vl2->addWidget(le2);

        rl->addWidget(w1); rl->addWidget(w2);
        layout->addWidget(row);
    };

    makeRow("开始温度", risenStartTempLineEdit, "结束温度", risenEndTempLineEdit);
    makeRow("最小速率", risenMinRateLineEdit,   "最大速率", risenMaxRateLineEdit);

    if (!ui->scrollAreaWidgetContents->layout()) {
        QVBoxLayout* sl = new QVBoxLayout(ui->scrollAreaWidgetContents);
        sl->setContentsMargins(0,0,0,0); sl->setSpacing(8);
    }
    ui->scrollAreaWidgetContents->layout()->addWidget(container);
    risenTmpWidgets.append(container);

    // 局部保存当前指针，供 lambda 捕获
    QLineEdit* leStart = risenStartTempLineEdit;
    QLineEdit* leEnd   = risenEndTempLineEdit;
    QLineEdit* leMin   = risenMinRateLineEdit;
    QLineEdit* leMax   = risenMaxRateLineEdit;

    connect(leStart, &QLineEdit::returnPressed, this, [=]() {
        if (calXLSXInstance)
            calXLSXInstance->getRisenStartTmp(this, leStart->text().toDouble());
    });
    connect(leEnd, &QLineEdit::returnPressed, this, [=]() {
        if (calXLSXInstance)
            calXLSXInstance->getRisenEndTmp(this, leEnd->text().toDouble());
    });
    connect(leMin, &QLineEdit::returnPressed, this, [=]() {
        if (!calXLSXInstance) return;
        double result = calXLSXInstance->getRisenMinRate();
        qDebug() << (leMin->text().toDouble() <= result ? "升温段最小速率合格" : "升温段最小速率不合格");
    });
    connect(leMax, &QLineEdit::returnPressed, this, [=]() {
        if (!calXLSXInstance) return;
        double result = calXLSXInstance->getRisenMaxRate();
        qDebug() << (leMax->text().toDouble() >= result ? "升温段最大速率合格" : "升温段最大速率不合格");
    });
}

void MainWidget::on_btnRemoveRisenTmp_clicked()
{
    if (!risenTmpWidgets.isEmpty()) {
        QWidget* w = risenTmpWidgets.takeLast();
        if (ui->scrollAreaWidgetContents->layout())
            ui->scrollAreaWidgetContents->layout()->removeWidget(w);
        w->deleteLater();
        risenTmpCount--;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// 保温段
// ─────────────────────────────────────────────────────────────────────────────
void MainWidget::on_btnAddHoldTmp_clicked()
{
    holdTmpCount++;

    QWidget* container = new QWidget(ui->scrollAreaWidgetContents_2);
    QVBoxLayout* layout = new QVBoxLayout(container);
    layout->setContentsMargins(8,8,8,8); layout->setSpacing(8);

    QLabel* label = new QLabel(QString("%1段").arg(holdTmpCount), container);
    label->setStyleSheet("font-weight:bold;");
    layout->addWidget(label);

    auto makeRow = [&](const QString& lbl1, QLineEdit*& le1,
                       const QString& lbl2, QLineEdit*& le2) {
        QWidget* row = new QWidget(container);
        QHBoxLayout* rl = new QHBoxLayout(row);
        rl->setContentsMargins(0,0,0,0); rl->setSpacing(8);
        QWidget* w1 = new QWidget(row); QVBoxLayout* vl1 = new QVBoxLayout(w1);
        vl1->setContentsMargins(0,0,0,0); vl1->addWidget(new QLabel(lbl1,w1));
        le1 = new QLineEdit(w1); le1->setPlaceholderText("输入值"); vl1->addWidget(le1);
        QWidget* w2 = new QWidget(row); QVBoxLayout* vl2 = new QVBoxLayout(w2);
        vl2->setContentsMargins(0,0,0,0); vl2->addWidget(new QLabel(lbl2,w2));
        le2 = new QLineEdit(w2); le2->setPlaceholderText("输入值"); vl2->addWidget(le2);
        rl->addWidget(w1); rl->addWidget(w2); layout->addWidget(row);
    };

    QLineEdit* leHoldStart = nullptr;
    QLineEdit* leHoldEnd   = nullptr;
    QLineEdit* leMinTime   = nullptr;
    QLineEdit* leMaxTime   = nullptr;
    makeRow("开始温度", leHoldStart, "结束温度", leHoldEnd);
    makeRow("最小保温时间", leMinTime, "最大保温时间", leMaxTime);

    if (!ui->scrollAreaWidgetContents_2->layout()) {
        QVBoxLayout* sl = new QVBoxLayout(ui->scrollAreaWidgetContents_2);
        sl->setContentsMargins(0,0,0,0); sl->setSpacing(8);
    }
    ui->scrollAreaWidgetContents_2->layout()->addWidget(container);
    holdTmpWidgets.append(container);

    connect(leHoldStart, &QLineEdit::returnPressed, this, [=]() {
        if (calXLSXInstance)
            calXLSXInstance->getHoldStartTmp(this, leHoldStart->text().toDouble());
    });
    connect(leHoldEnd, &QLineEdit::returnPressed, this, [=]() {
        if (calXLSXInstance)
            calXLSXInstance->getHoldEndTmp(this, leHoldEnd->text().toDouble());
    });
}

void MainWidget::on_btnRemoveHoldTmp_clicked()
{
    if (!holdTmpWidgets.isEmpty()) {
        QWidget* w = holdTmpWidgets.takeLast();
        if (ui->scrollAreaWidgetContents_2->layout())
            ui->scrollAreaWidgetContents_2->layout()->removeWidget(w);
        w->deleteLater();
        holdTmpCount--;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// 降温段
// ─────────────────────────────────────────────────────────────────────────────
void MainWidget::on_btnAddReduceTmp_clicked()
{
    reduceTmpCount++;

    QWidget* container = new QWidget(ui->scrollAreaWidgetContents_3);
    QVBoxLayout* layout = new QVBoxLayout(container);
    layout->setContentsMargins(8,8,8,8); layout->setSpacing(8);

    QLabel* label = new QLabel(QString("%1段").arg(reduceTmpCount), container);
    label->setStyleSheet("font-weight:bold;");
    layout->addWidget(label);

    auto makeRow = [&](const QString& lbl1, QLineEdit*& le1,
                       const QString& lbl2, QLineEdit*& le2) {
        QWidget* row = new QWidget(container);
        QHBoxLayout* rl = new QHBoxLayout(row);
        rl->setContentsMargins(0,0,0,0); rl->setSpacing(8);
        QWidget* w1 = new QWidget(row); QVBoxLayout* vl1 = new QVBoxLayout(w1);
        vl1->setContentsMargins(0,0,0,0); vl1->addWidget(new QLabel(lbl1,w1));
        le1 = new QLineEdit(w1); le1->setPlaceholderText("输入值"); vl1->addWidget(le1);
        QWidget* w2 = new QWidget(row); QVBoxLayout* vl2 = new QVBoxLayout(w2);
        vl2->setContentsMargins(0,0,0,0); vl2->addWidget(new QLabel(lbl2,w2));
        le2 = new QLineEdit(w2); le2->setPlaceholderText("输入值"); vl2->addWidget(le2);
        rl->addWidget(w1); rl->addWidget(w2); layout->addWidget(row);
    };

    QLineEdit* leRStart = nullptr, *leREnd = nullptr;
    QLineEdit* leRMin   = nullptr, *leRMax = nullptr;
    makeRow("开始温度", leRStart, "结束温度", leREnd);
    makeRow("最小速率", leRMin,   "最大速率", leRMax);

    if (!ui->scrollAreaWidgetContents_3->layout()) {
        QVBoxLayout* sl = new QVBoxLayout(ui->scrollAreaWidgetContents_3);
        sl->setContentsMargins(0,0,0,0); sl->setSpacing(8);
    }
    ui->scrollAreaWidgetContents_3->layout()->addWidget(container);
    reduceTmpWidgets.append(container);

    connect(leRStart, &QLineEdit::returnPressed, this, [=]() {
        if (calXLSXInstance)
            calXLSXInstance->getReduceStartTmp(this, leRStart->text().toDouble());
    });
    connect(leREnd, &QLineEdit::returnPressed, this, [=]() {
        if (calXLSXInstance)
            calXLSXInstance->getReduceEndTmp(this, leREnd->text().toDouble());
    });
    connect(leRMin, &QLineEdit::returnPressed, this, [=]() {
        if (!calXLSXInstance) return;
        double result = calXLSXInstance->getReduceMinRate();
        qDebug() << (leRMin->text().toDouble() <= result ? "降温段最小速率合格" : "降温段最小速率不合格");
    });
    connect(leRMax, &QLineEdit::returnPressed, this, [=]() {
        if (!calXLSXInstance) return;
        double result = calXLSXInstance->getReduceMaxRate();
        qDebug() << (leRMax->text().toDouble() >= result ? "降温段最大速率合格" : "降温段最大速率不合格");
    });
}

void MainWidget::on_btnRemoveReduceTmp_clicked()
{
    if (!reduceTmpWidgets.isEmpty()) {
        QWidget* w = reduceTmpWidgets.takeLast();
        if (ui->scrollAreaWidgetContents_3->layout())
            ui->scrollAreaWidgetContents_3->layout()->removeWidget(w);
        w->deleteLater();
        reduceTmpCount--;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// 压力限值比较
// ─────────────────────────────────────────────────────────────────────────────
void MainWidget::on_lineEdit_holdTmpPressureMin_returnPressed()
{
    if (ui->lineEdit_holdTmpPressureMin->text().isEmpty() || !calXLSXInstance) return;
    double minValue = calXLSXInstance->getHoldTmpMinPressure(ui->lineEdit_VPipeNum->text().toInt());
    qDebug() << (minValue >= ui->lineEdit_holdTmpPressureMin->text().toDouble()
                 ? "保温期间罐压下限合格" : "保温期间罐压下限不合格");
}

void MainWidget::on_lineEdit_holdTmpPressureMax_returnPressed()
{
    if (ui->lineEdit_holdTmpPressureMax->text().isEmpty() || !calXLSXInstance) return;
    double maxValue = calXLSXInstance->getHoldTmpMaxPressure(ui->lineEdit_VPipeNum->text().toInt());
    qDebug() << (maxValue <= ui->lineEdit_holdTmpPressureMax->text().toDouble()
                 ? "保温期间罐压上限合格" : "保温期间罐压上限不合格");
}

void MainWidget::on_lineEdit_reduceTmpPressureMin_returnPressed()
{
    if (ui->lineEdit_reduceTmpPressureMin->text().isEmpty() || !calXLSXInstance) return;
    double minValue = calXLSXInstance->getReduceTmpMinPreesure(ui->lineEdit_VPipeNum->text().toInt());
    qDebug() << (minValue >= ui->lineEdit_reduceTmpPressureMin->text().toDouble()
                 ? "降温期间罐压下限合格" : "降温期间罐压下限不合格");
}

void MainWidget::on_lineEdit_reduceTmpPressureMax_returnPressed()
{
    if (ui->lineEdit_reduceTmpPressureMax->text().isEmpty() || !calXLSXInstance) return;
    double maxValue = calXLSXInstance->getReduceTmpMaxPreesure(ui->lineEdit_VPipeNum->text().toInt());
    qDebug() << (maxValue <= ui->lineEdit_reduceTmpPressureMax->text().toDouble()
                 ? "降温期间罐压上限合格" : "降温期间罐压上限不合格");
}

// ─────────────────────────────────────────────────────────────────────────────
// 参数持久化：配置文件路径
// ─────────────────────────────────────────────────────────────────────────────
QString MainWidget::settingsFilePath()
{
    return QCoreApplication::applicationDirPath() + "/ias_settings.ini";
}

// ─────────────────────────────────────────────────────────────────────────────
// btnSave：保存当前页面所有输入值
// ─────────────────────────────────────────────────────────────────────────────
void MainWidget::on_btnSave_clicked()
{
    if (m_settingsKey.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先导入 Excel 文件再保存参数。");
        return;
    }

    QSettings s(settingsFilePath(), QSettings::IniFormat);
    s.beginGroup(m_settingsKey);

    // ── 固定 QLineEdit ──────────────────────────────────────────────────────
    s.setValue("VPipeNum",                  ui->lineEdit_VPipeNum->text());
    s.setValue("StandardPressure",          ui->lineEdit_StandardPressure->text());
    s.setValue("lineEdit_2",                ui->lineEdit_2->text());
    s.setValue("endTempMax",                ui->lineEdit_endTempMax->text());
    s.setValue("lineEdit_4",                ui->lineEdit_4->text());
    s.setValue("lineEdit_5",                ui->lineEdit_5->text());
    s.setValue("lineEdit_6",                ui->lineEdit_6->text());
    s.setValue("holdTmpPressureMin",        ui->lineEdit_holdTmpPressureMin->text());
    s.setValue("holdTmpPressureMax",        ui->lineEdit_holdTmpPressureMax->text());
    s.setValue("reduceTmpPressureMin",      ui->lineEdit_reduceTmpPressureMin->text());
    s.setValue("reduceTmpPressureMax",      ui->lineEdit_reduceTmpPressureMax->text());

    // ── 热电偶通道 ─────────────────────────────────────────────────────────
    s.setValue("thermocoupleCount", thermocoupleCount);
    for (int i = 0; i < thermocoupleWidgets.size(); ++i) {
        QLineEdit* le = thermocoupleWidgets[i]->findChild<QLineEdit*>();
        s.setValue(QString("tc_%1").arg(i + 1), le ? le->text() : "");
    }

    // ── 升温段（每段 4 个 QLineEdit：startTemp / endTemp / minRate / maxRate）
    s.setValue("risenTmpCount", risenTmpCount);
    for (int i = 0; i < risenTmpWidgets.size(); ++i) {
        QList<QLineEdit*> les = risenTmpWidgets[i]->findChildren<QLineEdit*>();
        QString p = QString("risen_%1_").arg(i + 1);
        s.setValue(p + "startTemp", les.size() > 0 ? les[0]->text() : "");
        s.setValue(p + "endTemp",   les.size() > 1 ? les[1]->text() : "");
        s.setValue(p + "minRate",   les.size() > 2 ? les[2]->text() : "");
        s.setValue(p + "maxRate",   les.size() > 3 ? les[3]->text() : "");
    }

    // ── 保温段（每段 4 个 QLineEdit：startTemp / endTemp / minTime / maxTime）
    s.setValue("holdTmpCount", holdTmpCount);
    for (int i = 0; i < holdTmpWidgets.size(); ++i) {
        QList<QLineEdit*> les = holdTmpWidgets[i]->findChildren<QLineEdit*>();
        QString p = QString("hold_%1_").arg(i + 1);
        s.setValue(p + "startTemp", les.size() > 0 ? les[0]->text() : "");
        s.setValue(p + "endTemp",   les.size() > 1 ? les[1]->text() : "");
        s.setValue(p + "minTime",   les.size() > 2 ? les[2]->text() : "");
        s.setValue(p + "maxTime",   les.size() > 3 ? les[3]->text() : "");
    }

    // ── 降温段（每段 4 个 QLineEdit：startTemp / endTemp / minRate / maxRate）
    s.setValue("reduceTmpCount", reduceTmpCount);
    for (int i = 0; i < reduceTmpWidgets.size(); ++i) {
        QList<QLineEdit*> les = reduceTmpWidgets[i]->findChildren<QLineEdit*>();
        QString p = QString("reduce_%1_").arg(i + 1);
        s.setValue(p + "startTemp", les.size() > 0 ? les[0]->text() : "");
        s.setValue(p + "endTemp",   les.size() > 1 ? les[1]->text() : "");
        s.setValue(p + "minRate",   les.size() > 2 ? les[2]->text() : "");
        s.setValue(p + "maxRate",   les.size() > 3 ? les[3]->text() : "");
    }

    s.endGroup();
    s.sync();

    QMessageBox::information(this, "保存成功",
        QString("参数已保存。\n下次导入「%1」时将自动恢复。").arg(m_settingsKey));
}

// ─────────────────────────────────────────────────────────────────────────────
// btnClear：清除已保存的配置并将页面恢复默认
// ─────────────────────────────────────────────────────────────────────────────
void MainWidget::on_btnClear_clicked()
{
    auto reply = QMessageBox::question(
        this, "确认清除",
        "确定要清除已保存的参数并将页面恢复为默认状态吗？\n此操作不可撤销。",
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

    if (reply != QMessageBox::Yes) return;

    // 删除该文件对应的配置记录
    if (!m_settingsKey.isEmpty()) {
        QSettings s(settingsFilePath(), QSettings::IniFormat);
        s.remove(m_settingsKey);
        s.sync();
    }

    resetToDefaults();
    QMessageBox::information(this, "已清除", "所有参数已清除，页面已恢复默认状态。");
}

// ─────────────────────────────────────────────────────────────────────────────
// loadSavedData：从配置文件恢复上次保存的值
// ─────────────────────────────────────────────────────────────────────────────
void MainWidget::loadSavedData()
{
    QSettings s(settingsFilePath(), QSettings::IniFormat);
    if (!s.childGroups().contains(m_settingsKey)) return;  // 没有历史记录

    s.beginGroup(m_settingsKey);

    // ── 固定 QLineEdit ──────────────────────────────────────────────────────
    auto restore = [&](QLineEdit* le, const QString& key, const QString& def = "") {
        le->setText(s.value(key, def).toString());
    };
    restore(ui->lineEdit_VPipeNum,              "VPipeNum");
    restore(ui->lineEdit_StandardPressure,      "StandardPressure");
    restore(ui->lineEdit_2,                     "lineEdit_2");
    restore(ui->lineEdit_endTempMax,            "endTempMax");
    restore(ui->lineEdit_4,                     "lineEdit_4", "10");
    restore(ui->lineEdit_5,                     "lineEdit_5");
    restore(ui->lineEdit_6,                     "lineEdit_6");
    restore(ui->lineEdit_holdTmpPressureMin,    "holdTmpPressureMin");
    restore(ui->lineEdit_holdTmpPressureMax,    "holdTmpPressureMax");
    restore(ui->lineEdit_reduceTmpPressureMin,  "reduceTmpPressureMin");
    restore(ui->lineEdit_reduceTmpPressureMax,  "reduceTmpPressureMax");

    // 还原真空管道号（同时触发内部逻辑）
    if (!ui->lineEdit_VPipeNum->text().isEmpty())
        VPipeNum = ui->lineEdit_VPipeNum->text().toInt();

    // ── 热电偶通道 ─────────────────────────────────────────────────────────
    int savedTc = s.value("thermocoupleCount", 0).toInt();
    for (int i = 0; i < savedTc; ++i) {
        on_btnAddThermocouple_clicked();
        QLineEdit* le = thermocoupleWidgets.last()->findChild<QLineEdit*>();
        if (le) le->setText(s.value(QString("tc_%1").arg(i + 1)).toString());
    }

    // ── 升温段 ──────────────────────────────────────────────────────────────
    int savedRisen = s.value("risenTmpCount", 0).toInt();
    for (int i = 0; i < savedRisen; ++i) {
        on_btnAddRisenTmp_clicked();
        QList<QLineEdit*> les = risenTmpWidgets.last()->findChildren<QLineEdit*>();
        QString p = QString("risen_%1_").arg(i + 1);
        if (les.size() > 0) les[0]->setText(s.value(p + "startTemp").toString());
        if (les.size() > 1) les[1]->setText(s.value(p + "endTemp").toString());
        if (les.size() > 2) les[2]->setText(s.value(p + "minRate").toString());
        if (les.size() > 3) les[3]->setText(s.value(p + "maxRate").toString());
    }

    // ── 保温段 ──────────────────────────────────────────────────────────────
    int savedHold = s.value("holdTmpCount", 0).toInt();
    for (int i = 0; i < savedHold; ++i) {
        on_btnAddHoldTmp_clicked();
        QList<QLineEdit*> les = holdTmpWidgets.last()->findChildren<QLineEdit*>();
        QString p = QString("hold_%1_").arg(i + 1);
        if (les.size() > 0) les[0]->setText(s.value(p + "startTemp").toString());
        if (les.size() > 1) les[1]->setText(s.value(p + "endTemp").toString());
        if (les.size() > 2) les[2]->setText(s.value(p + "minTime").toString());
        if (les.size() > 3) les[3]->setText(s.value(p + "maxTime").toString());
    }

    // ── 降温段 ──────────────────────────────────────────────────────────────
    int savedReduce = s.value("reduceTmpCount", 0).toInt();
    for (int i = 0; i < savedReduce; ++i) {
        on_btnAddReduceTmp_clicked();
        QList<QLineEdit*> les = reduceTmpWidgets.last()->findChildren<QLineEdit*>();
        QString p = QString("reduce_%1_").arg(i + 1);
        if (les.size() > 0) les[0]->setText(s.value(p + "startTemp").toString());
        if (les.size() > 1) les[1]->setText(s.value(p + "endTemp").toString());
        if (les.size() > 2) les[2]->setText(s.value(p + "minRate").toString());
        if (les.size() > 3) les[3]->setText(s.value(p + "maxRate").toString());
    }

    s.endGroup();
}

// ─────────────────────────────────────────────────────────────────────────────
// resetToDefaults：清空所有动态控件，固定 lineEdit 恢复空值/默认值
// ─────────────────────────────────────────────────────────────────────────────
void MainWidget::resetToDefaults()
{
    // 清空所有动态段（按从后往前删除，与 Remove 槽一致）
    while (!thermocoupleWidgets.isEmpty()) on_btnRemoveThermocouple_clicked();
    while (!risenTmpWidgets.isEmpty())     on_btnRemoveRisenTmp_clicked();
    while (!holdTmpWidgets.isEmpty())      on_btnRemoveHoldTmp_clicked();
    while (!reduceTmpWidgets.isEmpty())    on_btnRemoveReduceTmp_clicked();

    // 重置固定 QLineEdit
    ui->lineEdit_VPipeNum->clear();
    ui->lineEdit_StandardPressure->clear();
    ui->lineEdit_2->clear();
    ui->lineEdit_endTempMax->clear();
    ui->lineEdit_4->setText("10");   // 该字段有默认值
    ui->lineEdit_5->clear();
    ui->lineEdit_6->clear();
    ui->lineEdit_holdTmpPressureMin->clear();
    ui->lineEdit_holdTmpPressureMax->clear();
    ui->lineEdit_reduceTmpPressureMin->clear();
    ui->lineEdit_reduceTmpPressureMax->clear();

    // 重置内部状态变量
    VPipeNum = 0;

    // 隐藏图表区域
    hideChart();
}
