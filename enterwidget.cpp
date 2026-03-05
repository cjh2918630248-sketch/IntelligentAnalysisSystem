#include "enterwidget.h"

EnterWidget::EnterWidget(QWidget *parent)
    : QWidget(parent)
{
    resize(500, 120);

    pHLay = new QHBoxLayout(this);
    btnImport = new QPushButton("Import Excel");
    pPath = new QLabel(this);
    pEdit = new QLineEdit(this);

    pEdit->setObjectName("pEdit");
    pEdit->setMinimumWidth(50);

    pPath->setObjectName("pPath");
    pPath->setFixedSize(25,35);
    pPath->setText("File:");

    btnImport->setFixedSize(120, 30);

    pHLay->addWidget(pPath);
    pHLay->addWidget(pEdit);
    pHLay->setSpacing(10);
    pHLay->addWidget(btnImport);

    // connect(btnImport, &QPushButton::clicked, this, &EnterWidget::openMainWindow);
    connect(btnImport, &QPushButton::clicked, this, &EnterWidget::openFile);

}

EnterWidget::~EnterWidget()
{
    if(pVLay) {delete pVLay; pVLay = nullptr; qDebug() << "pVLay has been deleted";}
    if(pHLay) {delete pHLay; pHLay = nullptr; qDebug() << "pHLay has been deleted";}
    if(btnImport) {delete btnImport; btnImport = nullptr; qDebug() << "btnImport has been deleted";}
    if(pPath) {delete pPath; pPath = nullptr; qDebug() << "pPath has been deleted";}
    if(!fileName.isEmpty()) {fileName.clear(); qDebug() << "fileName has been clear";}
}

void EnterWidget::openMainWindow()
{
    MainWidget* mainWindow = new MainWidget();
    mainWindow->show();
}

QString EnterWidget::getFileName()
{
    if(!fileName.isEmpty())
    {
        return fileName;
    } else {
        return "Not Found File!";
    }
}

void EnterWidget::openFile()
{
    fileName = QFileDialog::getOpenFileName(this, tr("Select File"),
                            QDir::homePath(), tr("Excel (*.xlsx)"));
    if(!fileName.isEmpty())
    {
        qDebug() << fileName;
        QFile file(fileName);
        if(file.open(QIODevice::ReadOnly))
        {
            openMainWindow();
        }
    } else {
        QMessageBox::warning(this, tr("Error"), tr("Not Found File"));
    }
}
