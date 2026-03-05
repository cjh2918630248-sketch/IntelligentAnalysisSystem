#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>
#include <QApplication>
#include <QScrollArea>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

#include <OpenXLSX.hpp>

using namespace OpenXLSX;

namespace Ui {
class MainWidget;
}

class MainWidget : public QWidget
{
    Q_OBJECT

public:
    MainWidget(QWidget *parent = nullptr);
    ~MainWidget();

private slots:
    void on_btnQuit_clicked();

    void on_btnSelect_clicked();

    void on_btnAddThermocouple_clicked();

    void on_btnRemoveThermocouple_clicked();

private:
    void initRightTop();

    void showChart();      // 显示图表
    void hideChart();      // 隐藏图表

    void getXLSX();

    int getThermocoupleNumToXlsx(const int& num);

private:
    Ui::MainWidget *ui;

    QScrollArea* graphicsScrollArea = nullptr;
    QGraphicsView* graphicsView = nullptr;
    QGraphicsScene* scene = nullptr;

    XLDocument doc;

    int thermocoupleCount = 0;

    QList<QWidget*> thermocoupleWidgets;
};
#endif // MAINWIDGET_H
