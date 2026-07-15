#include "reportmanagerwidget.h"
#include "databasemanager.h"

#include <QInputDialog>
#include <QGroupBox>
#include <QScrollArea>
#include <QPixmap>
#include <QImage>
#include <QBuffer>
#include <QSqlError>

// ─────────────────────────────────────────────────────────────────────────────
ReportManagerWidget::ReportManagerWidget(QWidget* parent)
    : QWidget(parent)
{
    setWindowTitle("报表管理 - 乙方提交记录");
    setWindowFlags(Qt::Window);
    resize(900, 620);
    setupUI();
    refreshTable();
}

// ─────────────────────────────────────────────────────────────────────────────
void ReportManagerWidget::setupUI()
{
    QVBoxLayout* root = new QVBoxLayout(this);
    root->setContentsMargins(12, 12, 12, 12);
    root->setSpacing(10);

    // 标题栏
    QLabel* title = new QLabel("报表管理");
    title->setStyleSheet("font-size:16px; font-weight:bold; color:#1E293B;");
    root->addWidget(title);

    // 工具栏
    QHBoxLayout* toolbar = new QHBoxLayout();

    QLabel* filterLabel = new QLabel("筛选状态：");
    filterCombo = new QComboBox();
    filterCombo->addItem("全部",     "all");
    filterCombo->addItem("待审核",   "pending");
    filterCombo->addItem("已通过",   "approved");
    filterCombo->addItem("已驳回",   "rejected");
    filterCombo->setFixedWidth(120);
    connect(filterCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ReportManagerWidget::refreshTable);

    btnRefresh = new QPushButton("刷新");
    btnRefresh->setFixedWidth(70);
    connect(btnRefresh, &QPushButton::clicked, this, &ReportManagerWidget::refreshTable);

    labelCount = new QLabel();
    labelCount->setStyleSheet("color:#64748B;");

    toolbar->addWidget(filterLabel);
    toolbar->addWidget(filterCombo);
    toolbar->addWidget(btnRefresh);
    toolbar->addStretch();
    toolbar->addWidget(labelCount);
    root->addLayout(toolbar);

    // 表格
    table = new QTableWidget(0, 7);
    QStringList headers = {"ID", "文件名", "提交者", "提交时间", "状态", "编制人", "批准人"};
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    table->horizontalHeader()->setStretchLastSection(true);
    table->verticalHeader()->setDefaultSectionSize(26);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);
    table->setColumnWidth(0, 50);
    table->setColumnWidth(1, 200);
    table->setColumnWidth(2, 90);
    table->setColumnWidth(3, 150);
    table->setColumnWidth(4, 80);
    table->setColumnWidth(5, 90);
    root->addWidget(table);

    // 操作按钮
    QHBoxLayout* btnRow = new QHBoxLayout();
    btnView    = new QPushButton("查看详情");
    btnApprove = new QPushButton("审核通过");
    btnReject  = new QPushButton("审核驳回");
    btnDelete  = new QPushButton("删  除");

    btnView->setFixedHeight(34);
    btnApprove->setFixedHeight(34);
    btnReject->setFixedHeight(34);
    btnDelete->setFixedHeight(34);

    btnApprove->setStyleSheet(
        "QPushButton { background:#10B981; color:white; border-radius:5px; }"
        "QPushButton:hover { background:#059669; }");
    btnReject->setStyleSheet(
        "QPushButton { background:#F59E0B; color:white; border-radius:5px; }"
        "QPushButton:hover { background:#D97706; }");
    btnDelete->setStyleSheet(
        "QPushButton { background:#EF4444; color:white; border-radius:5px; }"
        "QPushButton:hover { background:#DC2626; }");

    connect(btnView,    &QPushButton::clicked, this, &ReportManagerWidget::onViewDetail);
    connect(btnApprove, &QPushButton::clicked, this, &ReportManagerWidget::onApprove);
    connect(btnReject,  &QPushButton::clicked, this, &ReportManagerWidget::onReject);
    connect(btnDelete,  &QPushButton::clicked, this, &ReportManagerWidget::onDelete);

    btnRow->addWidget(btnView);
    btnRow->addWidget(btnApprove);
    btnRow->addWidget(btnReject);
    btnRow->addStretch();
    btnRow->addWidget(btnDelete);
    root->addLayout(btnRow);
}

// ─────────────────────────────────────────────────────────────────────────────
// 刷新表格
// ─────────────────────────────────────────────────────────────────────────────
void ReportManagerWidget::refreshTable()
{
    if (!DatabaseManager::isConnected()) {
        QMessageBox::warning(this, "错误", "数据库未连接，无法加载报表列表。");
        return;
    }

    QString filter = filterCombo->currentData().toString();
    QSqlQuery q(DatabaseManager::database());

    if (filter == "all") {
        q.prepare("SELECT id, file_name, submitted_by, submitted_at, "
                  "status, author, approver FROM reports ORDER BY submitted_at DESC");
    } else {
        q.prepare("SELECT id, file_name, submitted_by, submitted_at, "
                  "status, author, approver FROM reports "
                  "WHERE status = :s ORDER BY submitted_at DESC");
        q.bindValue(":s", filter);
    }

    if (!q.exec()) {
        QMessageBox::critical(this, "查询失败", q.lastError().text());
        return;
    }

    table->setRowCount(0);
    int row = 0;
    while (q.next()) {
        table->insertRow(row);

        auto setCell = [&](int col, const QString& text, Qt::Alignment align = Qt::AlignLeft | Qt::AlignVCenter) {
            QTableWidgetItem* item = new QTableWidgetItem(text);
            item->setTextAlignment(align);
            table->setItem(row, col, item);
        };

        QString status = q.value("status").toString();
        QString statusText = status == "pending"  ? "⏳ 待审核" :
                             status == "approved" ? "✔ 已通过" :
                                                    "✖ 已驳回";

        setCell(0, q.value("id").toString(), Qt::AlignCenter);
        setCell(1, q.value("file_name").toString());
        setCell(2, q.value("submitted_by").toString(), Qt::AlignCenter);
        setCell(3, q.value("submitted_at").toDateTime().toString("yyyy-MM-dd HH:mm"), Qt::AlignCenter);
        setCell(4, statusText, Qt::AlignCenter);
        setCell(5, q.value("author").toString());
        setCell(6, q.value("approver").toString());

        // 着色
        QColor rowColor;
        if (status == "approved") rowColor = QColor("#F0FDF4");
        else if (status == "rejected") rowColor = QColor("#FFF7ED");
        else rowColor = QColor("#FFFFFF");

        for (int c = 0; c < table->columnCount(); ++c) {
            if (table->item(row, c))
                table->item(row, c)->setBackground(rowColor);
        }

        ++row;
    }

    labelCount->setText(QString("共 %1 条记录").arg(row));
}

// ─────────────────────────────────────────────────────────────────────────────
// 获取选中行的 ID
// ─────────────────────────────────────────────────────────────────────────────
int ReportManagerWidget::selectedReportId() const
{
    int row = table->currentRow();
    if (row < 0) return -1;
    QTableWidgetItem* item = table->item(row, 0);
    return item ? item->text().toInt() : -1;
}

// ─────────────────────────────────────────────────────────────────────────────
// 审核通过
// ─────────────────────────────────────────────────────────────────────────────
void ReportManagerWidget::onApprove()
{
    int id = selectedReportId();
    if (id < 0) { QMessageBox::warning(this, "提示", "请先选择一条报表记录"); return; }

    auto reply = QMessageBox::question(this, "确认",
        QString("确定将 ID=%1 的报表审核通过？").arg(id),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (reply != QMessageBox::Yes) return;

    updateStatus(id, "approved");
}

// ─────────────────────────────────────────────────────────────────────────────
// 审核驳回
// ─────────────────────────────────────────────────────────────────────────────
void ReportManagerWidget::onReject()
{
    int id = selectedReportId();
    if (id < 0) { QMessageBox::warning(this, "提示", "请先选择一条报表记录"); return; }

    bool ok = false;
    QString comment = QInputDialog::getText(
        this, "驳回意见",
        QString("请填写驳回原因（ID=%1）：").arg(id),
        QLineEdit::Normal, "", &ok);
    if (!ok) return;

    updateStatus(id, "rejected", comment);
}

// ─────────────────────────────────────────────────────────────────────────────
// 更新状态
// ─────────────────────────────────────────────────────────────────────────────
void ReportManagerWidget::updateStatus(int id, const QString& status, const QString& comment)
{
    if (!DatabaseManager::isConnected()) {
        QMessageBox::warning(this, "错误", "数据库未连接"); return;
    }
    QSqlQuery q(DatabaseManager::database());
    q.prepare("UPDATE reports SET status=:s, review_comment=:c, "
              "reviewed_at=NOW() WHERE id=:id");
    q.bindValue(":s",  status);
    q.bindValue(":c",  comment);
    q.bindValue(":id", id);

    if (q.exec()) {
        QString msg = (status == "approved") ? "审核已通过" : "已驳回";
        QMessageBox::information(this, "成功", msg);
        refreshTable();
    } else {
        QMessageBox::critical(this, "失败", q.lastError().text());
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// 查看详情
// ─────────────────────────────────────────────────────────────────────────────
void ReportManagerWidget::onViewDetail()
{
    int id = selectedReportId();
    if (id < 0) { QMessageBox::warning(this, "提示", "请先选择一条报表记录"); return; }
    showDetailDialog(id);
}

void ReportManagerWidget::showDetailDialog(int reportId)
{
    if (!DatabaseManager::isConnected()) return;

    QSqlQuery q(DatabaseManager::database());
    q.prepare("SELECT * FROM reports WHERE id = :id");
    q.bindValue(":id", reportId);
    if (!q.exec() || !q.next()) {
        QMessageBox::critical(this, "错误", "无法读取报表详情：" + q.lastError().text());
        return;
    }

    QDialog dlg(this);
    dlg.setWindowTitle(QString("报表详情 - ID: %1").arg(reportId));
    dlg.resize(680, 700);

    QVBoxLayout* vl = new QVBoxLayout(&dlg);
    vl->setContentsMargins(16, 16, 16, 16);
    vl->setSpacing(10);

    // 基本信息
    QGroupBox* infoBox = new QGroupBox("文档信息");
    QFormLayout* form  = new QFormLayout(infoBox);
    form->setSpacing(6);

    auto addField = [&](const QString& label, const QString& value) {
        QLabel* lbl = new QLabel(value.isEmpty() ? "（未填写）" : value);
        lbl->setWordWrap(true);
        form->addRow(label, lbl);
    };
    addField("文件名：",  q.value("file_name").toString());
    addField("编  制：",  q.value("author").toString());
    addField("校  对：",  q.value("checker").toString());
    addField("审  核：",  q.value("reviewer").toString());
    addField("批  准：",  q.value("approver").toString());
    addField("提交者：",  q.value("submitted_by").toString());
    addField("提交时间：",q.value("submitted_at").toDateTime().toString("yyyy-MM-dd HH:mm:ss"));

    QString status = q.value("status").toString();
    QString statusStr = status == "pending"  ? "⏳ 待审核" :
                        status == "approved" ? "✔ 已通过"  : "✖ 已驳回";
    addField("审核状态：", statusStr);
    if (!q.value("review_comment").toString().isEmpty())
        addField("驳回意见：", q.value("review_comment").toString());
    vl->addWidget(infoBox);

    // 正文内容
    QStringList secTitles = {"范围", "使用的文件", "零件清单", "工装信息",
                             "代表工装热电偶布置图", "工装尺寸示意图"};
    QStringList secKeys   = {"sec1_content","sec2_content","sec3_content",
                             "sec4_content","sec5_content","sec6_content"};

    QScrollArea* scroll = new QScrollArea();
    scroll->setWidgetResizable(true);
    QWidget* scrollContent = new QWidget();
    QVBoxLayout* scrollLayout = new QVBoxLayout(scrollContent);
    scrollLayout->setSpacing(8);

    for (int i = 0; i < secTitles.size(); ++i) {
        QGroupBox* secBox  = new QGroupBox(secTitles[i]);
        QVBoxLayout* secVl = new QVBoxLayout(secBox);
        QTextEdit* te = new QTextEdit();
        te->setReadOnly(true);
        te->setPlainText(q.value(secKeys[i]).toString());
        te->setMaximumHeight(100);
        secVl->addWidget(te);

        // 图片预览（仅 sec5/sec6）
        if (i >= 4) {
            QByteArray imgData = q.value(secKeys[i]).toByteArray();
            QString imgKey = (i == 4) ? "sec5_image" : "sec6_image";
            imgData = q.value(imgKey).toByteArray();
            if (!imgData.isEmpty()) {
                QImage img;
                img.loadFromData(imgData);
                if (!img.isNull()) {
                    QLabel* imgLabel = new QLabel();
                    imgLabel->setPixmap(QPixmap::fromImage(img).scaled(
                        300, 200, Qt::KeepAspectRatio, Qt::SmoothTransformation));
                    secVl->addWidget(imgLabel);
                }
            }
        }
        scrollLayout->addWidget(secBox);
    }
    scrollLayout->addStretch();
    scroll->setWidget(scrollContent);
    vl->addWidget(scroll);

    QPushButton* btnClose = new QPushButton("关闭");
    btnClose->setFixedWidth(80);
    connect(btnClose, &QPushButton::clicked, &dlg, &QDialog::accept);
    QHBoxLayout* btnRow = new QHBoxLayout();
    btnRow->addStretch();
    btnRow->addWidget(btnClose);
    vl->addLayout(btnRow);

    dlg.exec();
}

// ─────────────────────────────────────────────────────────────────────────────
// 删除
// ─────────────────────────────────────────────────────────────────────────────
void ReportManagerWidget::onDelete()
{
    int id = selectedReportId();
    if (id < 0) { QMessageBox::warning(this, "提示", "请先选择一条报表记录"); return; }

    auto reply = QMessageBox::question(this, "确认删除",
        QString("确定删除 ID=%1 的报表？此操作不可撤销！").arg(id),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (reply != QMessageBox::Yes) return;

    if (!DatabaseManager::isConnected()) {
        QMessageBox::warning(this, "错误", "数据库未连接"); return;
    }
    QSqlQuery q(DatabaseManager::database());
    q.prepare("DELETE FROM reports WHERE id = :id");
    q.bindValue(":id", id);

    if (q.exec()) {
        QMessageBox::information(this, "成功", "报表已删除");
        refreshTable();
    } else {
        QMessageBox::critical(this, "失败", q.lastError().text());
    }
}
