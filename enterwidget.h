#ifndef ENTERWIDGET_H
#define ENTERWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QFile>
#include <QDir>
#include <QFileDialog>
#include <QString>
#include <QDebug>
#include <QMessageBox>
#include <QCloseEvent>

#include "mainwidget.h"

class EnterWidget : public QWidget
{
    Q_OBJECT
public:
    EnterWidget(QWidget *parent = nullptr);
    ~EnterWidget();

    QString getFileName();

signals:
    void windowClosed();   // 用户点击窗口 X 关闭时发出

public:
    QString fileName;

protected:
    void closeEvent(QCloseEvent* event) override;

private:
    QVBoxLayout* pVLay   = nullptr;
    QHBoxLayout* pHLay   = nullptr;
    QPushButton* btnImport = nullptr;
    QLabel*      pPath   = nullptr;
    QLineEdit*   pEdit   = nullptr;

private slots:
    void openFile();

private:
    void openMainWindow();
};

#endif // ENTERWIDGET_H
