#ifndef CALXLSX_H
#define CALXLSX_H
#include <QDebug>
#include <QLineEdit>
#include <QDateTime>
#include <QVector>
#include <QStringList>
#include <functional>
#include <OpenXLSX.hpp>

#include "mainwidget.h"

using namespace OpenXLSX;

// 进度回调：(百分比 0-100状态)
using ProgressFn = std::function<void(int, const QString&)>;

class CalXLSX : public QWidget {
  Q_OBJECT

public:
  explicit CalXLSX(QWidget *parent = nullptr);
  explicit CalXLSX(const QString &fileName, QWidget *parent = nullptr);

  explicit CalXLSX(const QString &fileName, MainWidget* mainWidget,
                   ProgressFn progressFn = nullptr, QWidget *parent = nullptr);
  ~CalXLSX();

public:
  MainWidget* mainWidgetPtr = nullptr;
  double endTemp            = 0.0;
  double standardPressure   = 0.0;
  int holdTmpStartRow       = -1;
  int holdTmpEndRow         = -1;

  // 压力突变检测结果
  double pressureBeforeAir  = 0.0; // 压力突变中的较小值（通大气前袋内压临界值）
  double pressureAfterAir   = 0.0; // 压力突变中的较大值（通大气后首个压力值）

  double cellValue_risenRowIndex1 = 0.0;
  double risenMinRate             = 0.0;
  double risenMinRate_timeInterval= 0.0;
  double risenMinRate_tmpDiff     = 0.0;

  double risenMaxRate             = 0.0;
  double risenMaxRate_timeInterval= 0.0;
  double risenMaxRate_tmpDiff     = 0.0;

  double reduceMinRate             = 0.0;
  double reduceMinRate_timeInterval= 0.0;
  double reduceMinRate_tmpDiff     = 0.0;

  double reduceMaxRate             = 0.0;
  double reduceMaxRate_timeInterval= 0.0;
  double reduceMaxRate_tmpDiff     = 0.0;

  //核心业务方法
  void listListData(MainWidget* mainWidget);
  void listListDataByChannel(int channelNum); // 直接按通道号分析保温段
  void selectVPipe(int VPipeNum);
  void findPressureSurge(int VPipeNum); // 检测真空管道压力突变（差值>20）
  double getHoldTmpMinPressure(int VNum);
  double getHoldTmpMaxPressure(int VNum);
  double getReduceTmpMinPreesure(int VNum);
  double getReduceTmpMaxPreesure(int VNum);
  double calTmpRate(double startTmp, double endTmp);
  qint64 getTimeInterval();

  int getDataStartRow() const { return startRow; }
  int getDataRowCount() const { return rowCount; }
  int getDataColCount();
  QStringList getHeaderRow();

  /**
   * getAllTableData
   * @param maxRows        最多读取行数（默认 2000）
   * @param tableProgressFn 进度回调，参数为 0-100 之间的整数，
   *                        公式 = (已读单元格数) / (总单元格数) * 100
   */
  QVector<QStringList> getAllTableData(
      int maxRows = 2000,
      std::function<void(int)> tableProgressFn = nullptr);

  QVector<double> getTimeSeriesSeconds();
  QVector<double> getColumnDataByName(const QString& colName);

public slots:
  void onThermocoupleUpdated(int tcNum, const QString& channelNum);
  double getRisenStartTmp(MainWidget* mainWidget, double risenStartTempValue);
  double getRisenEndTmp(MainWidget* mainWidget, double risenEndTempValue);
  double getHoldStartTmp(MainWidget* mainWidget, double holdStartTempValue);
  double getHoldEndTmp(MainWidget* mainWidget, double holdEndTempValue);
  double getReduceStartTmp(MainWidget* mainWidget, double reduceStartTempValue);
  double getReduceEndTmp(MainWidget* mainWidget, double reduceEndTempValue);
  double getRisenMinRate();
  double getRisenMaxRate();
  double getReduceMinRate();
  double getReduceMaxRate();

private:
  void openXlsx(const QString &fileName);
  void initThermocoupleData(MainWidget* mainWidget);
  int  removeUnnecessaryRows();
  void selectTemp();
  int  countAllRows();
  int  findColumnByName(const QString& colName);

  XLDocument  doc;
  int startRow = 1;
  int rowCount = 0;

  ProgressFn m_progressFn; // 构造阶段的进度回调

  inline void reportProgress(int pct, const QString& msg) {
      if (m_progressFn) m_progressFn(pct, msg);
  }
};

#endif // CALXLSX_H
