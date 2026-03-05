#include "mainwidget.h"
#include "ui_mainwidget.h"
#include <QScopedPointer>

MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainWidget)
{
    ui->setupUi(this);
    resize(1000,800);
    initRightTop();
}

MainWidget::~MainWidget()
{
    delete ui;
}

void MainWidget::on_btnQuit_clicked()
{
    QApplication::quit();
}


void MainWidget::on_btnSelect_clicked()
{
    close();
}

void MainWidget::initRightTop()
{
    graphicsScrollArea = new QScrollArea();
    graphicsScrollArea->setVisible(false);  // 初始隐藏
    graphicsScrollArea->setWidgetResizable(true);
    graphicsScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    graphicsScrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    graphicsView = new QGraphicsView();
    scene = new QGraphicsScene();
    scene->setSceneRect(0, 0, 750, 600);
    graphicsView->setScene(scene);
    graphicsView->setRenderHint(QPainter::Antialiasing);
    graphicsView->setStyleSheet("border: 1px solid gray;");

    graphicsScrollArea->setWidget(graphicsView);

    // 创建控制按钮
    ui->showChartBtn->setFixedSize(60, 30);  // 宽度和高度根据字体调整
    ui->hideChartBtn->setFixedSize(60, 30);

    // 将按钮添加到底部布局
    ui->GraphicView->addWidget(ui->showChartBtn);
    ui->GraphicView->addWidget(ui->hideChartBtn);
    ui->GraphicView->addStretch();  // 添加弹性空间，使按钮靠左

    connect(ui->showChartBtn, &QPushButton::clicked, this, &MainWidget::showChart);
    connect(ui->hideChartBtn, &QPushButton::clicked, this, &MainWidget::hideChart);
}

void MainWidget::showChart()
{
    graphicsScrollArea->setVisible(true);
}

void MainWidget::hideChart()
{
    graphicsScrollArea->setVisible(false);
}

int MainWidget::getThermocoupleNumToXlsx(const int& num)
{
    qDebug() << "已选择的热电偶通道号: " << num;
    return num;
}


void MainWidget::on_btnAddThermocouple_clicked()
{
    thermocoupleCount++;
    qDebug() << "addThermocouple" << thermocoupleCount;

    //-----------------------------------------------------------------
    QWidget* container = new QWidget(ui->widget_editThermocouple);
    QHBoxLayout* layout = new QHBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(2);
    //-----------------------------------------------------------------

    QLabel* label = new QLabel(QString("热电偶%1").arg(thermocoupleCount),
                               container);
    QLineEdit* lineEdit_ThermocoupleNum = new QLineEdit(container);
    lineEdit_ThermocoupleNum->setMinimumSize(30,30);
    lineEdit_ThermocoupleNum->setMaximumSize(30,30);
    label->setMinimumSize(50,30);
    label->setMaximumSize(50,30);
    /*
     这两行代码会导致on_btnRemoveThermocouple_clicked槽函数执行时
     不会删除完整的热电偶模块(lineEdit和label控件)，只会删除空格
     ui->hLayout_newThermocouple->addWidget(label);
     ui->hLayout_newThermocouple->addWidget(lineEdit);
    */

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

