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
#include <QTableWidget>
#include <QHeaderView>
#include <QSplitter>
#include <QMessageBox>
#include <QTimer>
#include <QSettings>
#include <QFileInfo>

#include "loadingwidget.h"

#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QtCharts/QChart>

#include <OpenXLSX.hpp>

class CalXLSX;
class EnterWidget;
class ReportManagerWidget;
using namespace OpenXLSX;

namespace Ui {
class MainWidget;
}

class MainWidget : public QWidget
{
    Q_OBJECT

public:
    MainWidget(EnterWidget* enterWidget, QWidget *parent = nullptr);
    ~MainWidget();

    QString thermocoupleNum;
    QLineEdit* lineEdit_ThermocoupleNum = nullptr;
    EnterWidget* enterWidPtr = nullptr;

    int saveThermocoupleData();
    int VPipeNum = 0;

    QLineEdit* risenStartTempLineEdit   = nullptr;
    QLineEdit* risenEndTempLineEdit     = nullptr;
    QLineEdit* holdStartStartTempLineEdit  = nullptr;
    QLineEdit* holdStartEndTempLineEdit    = nullptr;
    QLineEdit* reduceStartStartTempLineEdit = nullptr;
    QLineEdit* reduceStartEndTempLineEdit   = nullptr;
    QLineEdit* risenMinRateLineEdit     = nullptr;
    QLineEdit* risenMaxRateLineEdit     = nullptr;

    int getThermocoupleNum();

signals:
    void thermocoupleUpdated(int thermocoupleNum, const QString& channelNum);

private slots:
    void on_btnQuit_clicked();
    void on_btnSelect_clicked();
    void on_btnReport_clicked();   // 现在打开报表管理
    void on_btnAddThermocouple_clicked();
    void on_btnRemoveThermocouple_clicked();
    void on_lineEdit_VPipeNum_returnPressed();
    void on_lineEdit_endTempMax_returnPressed();
    void on_lineEdit_StandardPressure_returnPressed();
    void on_btnAddRisenTmp_clicked();
    void on_btnRemoveRisenTmp_clicked();
    void on_btnAddHoldTmp_clicked();
    void on_btnRemoveHoldTmp_clicked();
    void on_btnAddReduceTmp_clicked();
    void on_btnRemoveReduceTmp_clicked();
    void on_lineEdit_VBeforeAir_returnPressed();
    void on_lineEdit_VAfterAir_returnPressed();
    void on_lineEdit_holdTmpPressureMin_returnPressed();
    void on_lineEdit_holdTmpPressureMax_returnPressed();
    void on_lineEdit_reduceTmpPressureMin_returnPressed();
    void on_lineEdit_reduceTmpPressureMax_returnPressed();
    void on_btnOutputXLSX_clicked();
    void on_btnSave_clicked();
    void on_btnClear_clicked();

private:
    void initXLSX(EnterWidget* enterWid);
    void initRightTop();
    void populateDataTable();

    void showChart();
    void hideChart();

    // ── 参数持久化 ──────────────────────────────────
    void loadSavedData();      // 从 QSettings 恢复上次保存的值
    void resetToDefaults();    // 清空所有动态控件 + 固定 lineEdit

    static QString settingsFilePath(); // 配置文件路径（程序目录/settings.ini）

    QChartView* buildTempChart();
    QChartView* buildPressureChart();
    QChartView* buildCombinedChart();

    int  getThermocoupleNumToXlsx(const int& num);
    void compareEndTmp();
    void compareStandardPressure();

private:
    Ui::MainWidget *ui;

    // 图表区域（动态创建，插入到 widget_rightTop 布局）
    QScrollArea*  graphicsScrollArea = nullptr;
    QWidget*      chartsContainer    = nullptr;
    QVBoxLayout*  chartsLayout       = nullptr;

    int thermocoupleCount = 0;
    int risenTmpCount     = 0;
    int holdTmpCount      = 0;
    int reduceTmpCount    = 0;

    QList<QWidget*> thermocoupleWidgets;
    QList<QWidget*> risenTmpWidgets;
    QList<QWidget*> holdTmpWidgets;
    QList<QWidget*> reduceTmpWidgets;

    CalXLSX*             calXLSXInstance    = nullptr;
    ReportManagerWidget* reportManagerWidget = nullptr;
    LoadingWidget*       loadingWidget      = nullptr;

    // QSettings 分组键 = Excel 文件名（含扩展名），用于区分不同表格的配置
    QString m_settingsKey;
};


#endif // MAINWIDGET_H
