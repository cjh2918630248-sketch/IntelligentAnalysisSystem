#include "enterwidget.h"

EnterWidget::EnterWidget(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("航空复合材料智能固化处理系统");
    setFixedSize(520, 140);

    // 整体居中卡片样式
    setStyleSheet(R"(
        QWidget#EnterWidget_root, EnterWidget {
            background-color: #F1F5F9;
        }
    )");

    QVBoxLayout* root = new QVBoxLayout(this);
    root->setContentsMargins(24, 20, 24, 20);
    root->setSpacing(12);

    // 标题
    QLabel* title = new QLabel("航空复合材料智能固化处理系统");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet(
        "font-size:14px; font-weight:bold; color:#1E293B; background:transparent;");
    root->addWidget(title);

    // 输入行
    pHLay     = new QHBoxLayout();
    pPath     = new QLabel("文件：");
    pEdit     = new QLineEdit();
    btnImport = new QPushButton("导入 Excel");

    pPath->setFixedWidth(40);
    pPath->setStyleSheet("background:transparent; color:#64748B;");

    pEdit->setPlaceholderText("请选择 .xlsx 文件...");
    pEdit->setReadOnly(true);
    pEdit->setObjectName("pEdit");
    pEdit->setMinimumWidth(200);

    btnImport->setFixedSize(110, 32);
    btnImport->setObjectName("btnImportExcel");
    btnImport->setStyleSheet(R"(
        QPushButton {
            background-color: #2563EB;
            color: white;
            border-radius: 6px;
            font-size: 13px;
            font-weight: 500;
        }
        QPushButton:hover   { background-color: #1D4ED8; }
        QPushButton:pressed { background-color: #1E40AF; }
    )");

    pHLay->addWidget(pPath);
    pHLay->addWidget(pEdit, 1);
    pHLay->setSpacing(8);
    pHLay->addWidget(btnImport);
    root->addLayout(pHLay);

    connect(btnImport, &QPushButton::clicked, this, &EnterWidget::openFile);
}

EnterWidget::~EnterWidget()
{
}

void EnterWidget::closeEvent(QCloseEvent* event)
{
    emit windowClosed();
    event->accept();
}

void EnterWidget::openMainWindow()
{
    MainWidget* mainWindow = new MainWidget(this);
    mainWindow->show();
    this->hide();
}

QString EnterWidget::getFileName()
{
    return fileName.isEmpty() ? "Not Found File!" : fileName;
}

void EnterWidget::openFile()
{
    fileName = QFileDialog::getOpenFileName(
        this, tr("选择 Excel 文件"),
        QDir::homePath(), tr("Excel 文件 (*.xlsx)"));

    if (!fileName.isEmpty()) {
        pEdit->setText(fileName);
        QFile file(fileName);
        if (file.open(QIODevice::ReadOnly))
        {
            file.close();
            openMainWindow();
        } else {
            QMessageBox::warning(this, "错误", "无法打开该文件，请检查文件权限。");
        }
    }
}
