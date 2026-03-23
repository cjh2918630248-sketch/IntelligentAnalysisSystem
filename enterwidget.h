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

#include "mainwidget.h"

class EnterWidget : public QWidget
{
    Q_OBJECT
public:
    EnterWidget(QWidget *parent = nullptr);
    ~EnterWidget();

    QString getFileName();

public:
    QString fileName;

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
