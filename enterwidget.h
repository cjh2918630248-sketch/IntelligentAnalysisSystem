#ifndef ENTERWIDGET_H
#define ENTERWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QFile>
#include <QFileDialog>
#include <QString>
#include <QDebug>
#include <QMessageBox>
#include "mainwidget.h"

class EnterWidget : public QWidget
{
    Q_OBJECT
public:
    EnterWidget(QWidget *parent = nullptr);
    ~EnterWidget();

private:
    QVBoxLayout* pVLay = nullptr;
    QHBoxLayout* pHLay = nullptr;
    QPushButton* btnImport = nullptr;
    QLabel* pPath = nullptr;
    QLineEdit* pEdit =nullptr;
    QString fileName = NULL;


private slots:
    void openFile();

private:
    void openMainWindow();
    QString getFileName();
};

#endif // ENTERWIDGET_H
