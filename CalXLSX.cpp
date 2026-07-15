#include "CalXLSX.h"

CalXLSX::CalXLSX(QWidget *parent)
    : QWidget{parent}
{
}

CalXLSX::~CalXLSX()
{
    if (doc.isOpen()) {
        doc.close();
    }
    // 修复Bug: mainWidgetPtr 由 MainWidget 父子关系管理，此处不应 delete，否则双重释放
}

CalXLSX::CalXLSX(const QString &fileName, QWidget *parent)
    : QWidget{parent}
{
    openXlsx(fileName);
}

CalXLSX::CalXLSX(const QString &fileName, MainWidget* mainWidget,
                   ProgressFn progressFn, QWidget *parent)
    : QWidget{parent}, mainWidgetPtr(mainWidget), m_progressFn(progressFn)
{
    reportProgress(2,  "正在打开 Excel 文件...");
    openXlsx(fileName);

    reportProgress(8,  "正在统计数据行数...");
    countAllRows();

    if (mainWidgetPtr) {
        connect(mainWidgetPtr, &MainWidget::thermocoupleUpdated,
                this, &CalXLSX::onThermocoupleUpdated);
    }

    reportProgress(13, "正在定位数据起始行...");
    removeUnnecessaryRows();
    selectTemp();

    reportProgress(18, "正在解析时间序列...");
    getTimeInterval();

    reportProgress(20, "文件结构解析完成");
}

// ─────────────────────────────────────────────────────────────────────────────
// 槽：热电偶更新
// ─────────────────────────────────────────────────────────────────────────────
void CalXLSX::onThermocoupleUpdated(int tcNum, const QString &channelNum)
{
    qDebug() << "CalXLSX收到热电偶更新:" << tcNum << "=" << channelNum;
}

// ─────────────────────────────────────────────────────────────────────────────
// 私有：打开文件
// ─────────────────────────────────────────────────────────────────────────────
void CalXLSX::openXlsx(const QString& fileName)
{
    doc.open(fileName.toStdString());
    qDebug() << "open xlsx:" << fileName;
}

void CalXLSX::initThermocoupleData(MainWidget* mainWidget)
{
    qDebug() << "获取到的热电偶通道:" << mainWidget->saveThermocoupleData();
}

int CalXLSX::countAllRows()
{
    auto wks = doc.workbook().worksheet(1);
    rowCount = wks.rowCount();
    qDebug() << "总行数:" << rowCount;
    return rowCount;
}

int CalXLSX::removeUnnecessaryRows()
{
    qDebug() << "removeUnnecessaryRows";
    auto wks = doc.workbook().worksheet(1);
    for (startRow = 1; startRow <= 15; startRow++) {
        int count = 0;
        for (auto& cell : wks.row(startRow).cells()) {
            if (!cell.empty()) count++;
        }
        if (count > 15) {
            qDebug() << "第" << startRow << "行作为起始行";
            break;
        }
    }
    return startRow;
}

void CalXLSX::selectTemp()
{
    qDebug() << "CalXLSX::selectTemp 从第" << startRow << "行开始";
    auto wks = doc.workbook().worksheet(1);
    for (auto& cell : wks.row(startRow).cells()) {
        std::cout << cell.value() << std::endl;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// 私有：通用按列名查找列号（在 startRow 行查找）
// ─────────────────────────────────────────────────────────────────────────────
int CalXLSX::findColumnByName(const QString& colName)
{
    auto wks = doc.workbook().worksheet(1);
    for (int col = 1; col <= 300; col++) {
        std::string cellVal = wks.cell(XLCellReference(startRow, col)).value().getString();
        if (colName == QString::fromStdString(cellVal)) {
            return col;
        }
        // 碰到空列即停止搜索（列头区域结束）
        if (cellVal.empty() && col > 10) break;
    }
    return -1;
}

// ─────────────────────────────────────────────────────────────────────────────
// 获取时间间隔（分钟）—— 修复：timeCol 未初始化导致的 UB
// ─────────────────────────────────────────────────────────────────────────────
qint64 CalXLSX::getTimeInterval()
{
    auto wks = doc.workbook().worksheet(1);
    int timeCol = -1;
    int timeDataRow = -1;

    for (int col = 1; col <= 10; col++) {
        std::string cell = wks.cell(XLCellReference(startRow, col)).value().getString();
        if (cell.find("Time") != std::string::npos) {
            timeCol = col;
            qDebug() << "已找到时间列:" << timeCol;
            break;
        }
    }
    if (timeCol == -1) {
        qDebug() << "未找到时间列";
        return -1;
    }

    for (int row = startRow; row <= rowCount; row++) {
        std::string timeStr = wks.cell(XLCellReference(row, timeCol)).value().getString();
        QDateTime dt = QDateTime::fromString(QString::fromStdString(timeStr), "dd.MM.yyyy HH:mm:ss");
        if (dt.isValid()) {
            timeDataRow = row;
            break;
        }
    }
    if (timeDataRow == -1) return -1;

    for (int row = timeDataRow + 1; row <= rowCount; row++) {
        std::string s1 = wks.cell(XLCellReference(row,   timeCol)).value().getString();
        std::string s0 = wks.cell(XLCellReference(row-1, timeCol)).value().getString();
        QDateTime dt1 = QDateTime::fromString(QString::fromStdString(s1), "dd.MM.yyyy HH:mm:ss");
        QDateTime dt0 = QDateTime::fromString(QString::fromStdString(s0), "dd.MM.yyyy HH:mm:ss");
        qint64 diff = qAbs(dt1.secsTo(dt0));
        if (diff > 0) {
            qDebug() << "时间差:" << diff << "秒 /" << diff/60 << "分钟";
            return diff / 60;
        }
    }
    return -1;
}

// ─────────────────────────────────────────────────────────────────────────────
// 数据访问：列数
// ─────────────────────────────────────────────────────────────────────────────
int CalXLSX::getDataColCount()
{
    auto wks = doc.workbook().worksheet(1);
    int count = 0;
    for (int col = 1; col <= 500; col++) {
        auto cell = wks.cell(XLCellReference(startRow, col));
        if (cell.empty()) break;
        count++;
    }
    return count;
}

// ─────────────────────────────────────────────────────────────────────────────
// 数据访问：表头行
// ─────────────────────────────────────────────────────────────────────────────
QStringList CalXLSX::getHeaderRow()
{
    auto wks = doc.workbook().worksheet(1);
    QStringList headers;
    for (int col = 1; col <= 500; col++) {
        auto cell = wks.cell(XLCellReference(startRow, col));
        if (cell.empty()) break;
        headers << QString::fromStdString(cell.value().getString());
    }
    return headers;
}

// ─────────────────────────────────────────────────────────────────────────────
// 数据访问：所有表格数据（从 listStartRow 开始）
// ─────────────────────────────────────────────────────────────────────────────
QVector<QStringList> CalXLSX::getAllTableData(int maxRows,
    std::function<void(int)> tableProgressFn)
{
    auto wks = doc.workbook().worksheet(1);
    QVector<QStringList> result;
    int colCount = getDataColCount();
    if (colCount == 0) return result;

    int dataBegin  = startRow + 2;
    int dataEnd    = qMin(rowCount, dataBegin + maxRows - 1);
    int totalRows  = qMax(1, dataEnd - dataBegin + 1);
    // 用于按"已读单元格/总单元格"计算进度的计数器
    qint64 totalCells = static_cast<qint64>(totalRows) * colCount;
    qint64 cellsRead  = 0;
    int    lastPct    = -1;

    for (int row = dataBegin; row <= dataEnd; row++) {
        QStringList rowData;
        bool rowEmpty = true;
        for (int col = 1; col <= colCount; col++) {
            auto cell = wks.cell(XLCellReference(row, col));
            QString val;
            auto type = cell.value().type();
            if (type == XLValueType::Float || type == XLValueType::Integer) {
                val = QString::number(static_cast<double>(cell.value()), 'f', 4);
            } else {
                val = QString::fromStdString(cell.value().getString());
            }
            if (!val.isEmpty()) rowEmpty = false;
            rowData << val;
            ++cellsRead;
        }
        if (rowEmpty) break;
        result << rowData;

        // 每行结束时按"已读单元格/总单元格"更新进度（避免频繁回调影响性能）
        if (tableProgressFn) {
            int pct = static_cast<int>(100LL * cellsRead / totalCells);
            if (pct != lastPct) {          // 整数变化才回调
                lastPct = pct;
                tableProgressFn(pct);
            }
        }
    }

    if (tableProgressFn) tableProgressFn(100);
    return result;
}

// ─────────────────────────────────────────────────────────────────────────────
// 数据访问：时间序列（秒，从第一个数据点为0开始）
// ─────────────────────────────────────────────────────────────────────────────
QVector<double> CalXLSX::getTimeSeriesSeconds()
{
    auto wks = doc.workbook().worksheet(1);
    int timeCol = -1;
    for (int col = 1; col <= 10; col++) {
        std::string cell = wks.cell(XLCellReference(startRow, col)).value().getString();
        if (cell.find("Time") != std::string::npos) { timeCol = col; break; }
    }
    if (timeCol == -1) return {};

    QVector<double> times;
    QDateTime t0;
    bool firstFound = false;
    for (int row = startRow + 1; row <= rowCount; row++) {
        std::string ts = wks.cell(XLCellReference(row, timeCol)).value().getString();
        QDateTime dt = QDateTime::fromString(QString::fromStdString(ts), "dd.MM.yyyy HH:mm:ss");
        if (!dt.isValid()) continue;
        if (!firstFound) { t0 = dt; firstFound = true; }
        times << static_cast<double>(t0.secsTo(dt));
    }
    return times;
}

// ─────────────────────────────────────────────────────────────────────────────
// 数据访问：按列名获取数值列数据
// ─────────────────────────────────────────────────────────────────────────────
QVector<double> CalXLSX::getColumnDataByName(const QString& colName)
{
    auto wks = doc.workbook().worksheet(1);
    int col = findColumnByName(colName);
    if (col == -1) {
        qDebug() << "getColumnDataByName: 未找到列" << colName;
        return {};
    }

    QVector<double> data;
    for (int row = startRow + 2; row <= rowCount; row++) {
        auto cell = wks.cell(XLCellReference(row, col));
        auto type = cell.value().type();
        if (type == XLValueType::Float || type == XLValueType::Integer) {
            data << static_cast<double>(cell.value());
        } else {
            break; // 遇到非数值行则停止
        }
    }
    return data;
}

// ─────────────────────────────────────────────────────────────────────────────
// selectVPipe
// ─────────────────────────────────────────────────────────────────────────────
void CalXLSX::selectVPipe(int VPipeNum)
{
    qDebug() << "CalXLSX::selectVPipe, VPipeNum:" << VPipeNum;
    auto wks = doc.workbook().worksheet(1);
    int listStartRow = startRow;
    QString completeVPipeNum_VL = "VL " + QString::number(VPipeNum);
    qDebug() << "completeVPipeNum_VL:" << completeVPipeNum_VL;

    int listCol = findColumnByName(completeVPipeNum_VL);
    if (listCol == -1) {
        qDebug() << "未找到" << completeVPipeNum_VL;
        return;
    }
    qDebug() << completeVPipeNum_VL << "所在位置:" << listStartRow << "行" << listCol << "列";

    bool isHeaderRow = !(wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Float
                      || wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Integer);
    int dataStart = isHeaderRow ? listStartRow + 2 : listStartRow;
    standardPressure = wks.cell(XLCellReference(dataStart, listCol)).value();
    qDebug() << "读取到的升温前袋内压:" << standardPressure;

    // 检测压力突变，计算通大气前/后临界压力
    findPressureSurge(VPipeNum);
}

// ─────────────────────────────────────────────────────────────────────────────
// findPressureSurge：扫描真空管道列，检测首次压力突变（相邻行差值绝对值>20）
//   pressureBeforeAir = 突变两值中的较小值（通大气前临界值）
//   pressureAfterAir  = 突变两值中的较大值（通大气后首个值）
// ─────────────────────────────────────────────────────────────────────────────
void CalXLSX::findPressureSurge(int VPipeNum)
{
    pressureBeforeAir = 0.0;
    pressureAfterAir  = 0.0;

    auto wks = doc.workbook().worksheet(1);
    QString name = "VL " + QString::number(VPipeNum);
    int col = findColumnByName(name);
    if (col == -1) {
        qDebug() << "findPressureSurge: 未找到列" << name;
        return;
    }

    int dataStart = startRow + 2; // 真实数据起始行（跳过表头和单位行）

    for (int row = dataStart + 1; row <= rowCount; row++) {
        auto prevCell = wks.cell(XLCellReference(row - 1, col));
        auto currCell = wks.cell(XLCellReference(row,     col));

        auto prevType = prevCell.value().type();
        auto currType = currCell.value().type();

        bool prevIsNum = (prevType == XLValueType::Float || prevType == XLValueType::Integer);
        bool currIsNum = (currType == XLValueType::Float || currType == XLValueType::Integer);

        if (!prevIsNum || !currIsNum) break; // 超出数据区域

        double prevVal = static_cast<double>(prevCell.value());
        double currVal = static_cast<double>(currCell.value());

        if (qAbs(currVal - prevVal) > 20.0) {
            pressureBeforeAir = qMin(prevVal, currVal); // 较小值 = 通大气前临界值
            pressureAfterAir  = qMax(prevVal, currVal); // 较大值 = 通大气后首个值
            qDebug() << "检测到压力突变: 行" << row
                     << "前值=" << prevVal << "后值=" << currVal
                     << "通大气前临界值=" << pressureBeforeAir
                     << "通大气后首个值=" << pressureAfterAir;
            return;
        }
    }
    qDebug() << "findPressureSurge: 未检测到差值>20的压力突变";
}

// ─────────────────────────────────────────────────────────────────────────────
// 保温段压力统计（通用：在 [fromRow, toRow] 范围内找min/max）
// ─────────────────────────────────────────────────────────────────────────────
double CalXLSX::getHoldTmpMinPressure(int VNum)
{
    auto wks = doc.workbook().worksheet(1);
    QString name = "VL " + QString::number(VNum);
    int col = findColumnByName(name);
    if (col == -1) { qDebug() << "未找到" << name; return -1; }
    if (holdTmpStartRow == -1 || holdTmpEndRow == -1) { qDebug() << "保温段未确定"; return -1; }

    double minVal = std::numeric_limits<double>::max();
    for (int row = holdTmpStartRow; row <= holdTmpEndRow; row++) {
        double v = wks.cell(XLCellReference(row, col)).value();
        if (v < minVal) minVal = v;
    }
    qDebug() << "保温段压力最小值:" << minVal;
    return minVal;
}

double CalXLSX::getHoldTmpMaxPressure(int VNum)
{
    auto wks = doc.workbook().worksheet(1);
    QString name = "VL " + QString::number(VNum);
    int col = findColumnByName(name);
    if (col == -1) { qDebug() << "未找到" << name; return -1; }
    if (holdTmpStartRow == -1 || holdTmpEndRow == -1) { qDebug() << "保温段未确定"; return -1; }

    double maxVal = -std::numeric_limits<double>::max();
    for (int row = holdTmpStartRow; row <= holdTmpEndRow; row++) {
        double v = wks.cell(XLCellReference(row, col)).value();
        if (v > maxVal) maxVal = v;
    }
    qDebug() << "保温段压力最大值:" << maxVal;
    return maxVal;
}

double CalXLSX::getReduceTmpMinPreesure(int VNum)
{
    auto wks = doc.workbook().worksheet(1);
    QString name = "VL " + QString::number(VNum);
    int col = findColumnByName(name);
    if (col == -1) { qDebug() << "未找到" << name; return -1; }
    if (holdTmpEndRow == -1) { qDebug() << "保温段结束行未确定"; return -1; }

    double minVal = std::numeric_limits<double>::max();
    for (int row = holdTmpEndRow; row <= rowCount; row++) {
        auto cell = wks.cell(XLCellReference(row, col));
        auto type = cell.value().type();
        if (type != XLValueType::Float && type != XLValueType::Integer)
            break;
        double v = static_cast<double>(cell.value());
        if (v == 0.0) break;
        if (v < minVal) minVal = v;
    }
    if (minVal == std::numeric_limits<double>::max()) {
        qDebug() << "降温过程未找到有效压力数据";
        return -1;
    }
    qDebug() << "降温过程压力最小值:" << minVal;
    return minVal;
}

double CalXLSX::getReduceTmpMaxPreesure(int VNum)
{
    auto wks = doc.workbook().worksheet(1);
    QString name = "VL " + QString::number(VNum);
    int col = findColumnByName(name);
    if (col == -1) { qDebug() << "未找到" << name; return -1; }
    if (holdTmpEndRow == -1) { qDebug() << "保温段结束行未确定"; return -1; }

    double maxVal = -std::numeric_limits<double>::max();
    for (int row = holdTmpEndRow; row <= rowCount; row++) {
        auto cell = wks.cell(XLCellReference(row, col));
        auto type = cell.value().type();
        if (type != XLValueType::Float && type != XLValueType::Integer)
            break;
        double v = static_cast<double>(cell.value());
        if (v == 0.0) break;
        if (v > maxVal) maxVal = v;
    }
    if (maxVal == -std::numeric_limits<double>::max()) {
        qDebug() << "降温过程未找到有效压力数据";
        return -1;
    }
    qDebug() << "降温过程压力最大值:" << maxVal;
    return maxVal;
}

double CalXLSX::calTmpRate(double /*startTmp*/, double /*endTmp*/)
{
    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
// listListData / listListDataByChannel：遍历TC列，确定保温段起止行
// ─────────────────────────────────────────────────────────────────────────────
void CalXLSX::listListData(MainWidget* mainWidget)
{
    int channelNum = mainWidget->saveThermocoupleData();
    listListDataByChannel(channelNum);
}

void CalXLSX::listListDataByChannel(int channelNum)
{
    auto wks = doc.workbook().worksheet(1);
    int listStartRow = startRow;
    int consecutiveCount = 0;
    bool foundHoldTmpStart = false;
    double holdTmpDif;

    qDebug() << "CalXLSX::listListDataByChannel listStartRow:" << listStartRow;
    QString completeChannelNum_TC = "TC " + QString::number(channelNum);
    qDebug() << "completeChannelNum_TC:" << completeChannelNum_TC;

    int listCol = findColumnByName(completeChannelNum_TC);
    if (listCol == -1) {
        qDebug() << "未找到" << completeChannelNum_TC;
        return;
    }
    qDebug() << completeChannelNum_TC << "所在位置:" << listStartRow << "行" << listCol << "列";

    endTemp = wks.cell(XLCellReference(rowCount, listCol)).value();
    qDebug() << "endTemp =" << endTemp;

    if (!(wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Float
       || wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Integer)) {
        listStartRow += 2;
    }
    qDebug() << "数据起始行:" << listStartRow;

    holdTmpStartRow = -1;
    holdTmpEndRow   = -1;

    for (int row = listStartRow; row <= rowCount; row++) {
        double cellValue = wks.cell(XLCellReference(row, listCol)).value();
        qDebug() << cellValue;
        if (cellValue == 0.0) break;

        if (row >= listStartRow + 1) {
            double thisVal = wks.cell(XLCellReference(row,   listCol)).value();
            double prevVal = wks.cell(XLCellReference(row-1, listCol)).value();
            holdTmpDif = thisVal - prevVal;

            if (fabs(holdTmpDif) <= 0.3) {
                consecutiveCount++;
                if (consecutiveCount >= 15 && !foundHoldTmpStart) {
                    holdTmpStartRow = row - 14;
                    double startTemp = wks.cell(XLCellReference(holdTmpStartRow, listCol)).value();
                    qDebug() << "保温段起始行:" << holdTmpStartRow << "开始温度:" << startTemp;
                    foundHoldTmpStart = true;
                }
            } else {
                consecutiveCount = 0;
            }

            if (foundHoldTmpStart && holdTmpEndRow == -1) {
                double holdTmpEndIndex  = wks.cell(XLCellReference(row, listCol)).value();
                double holdTmpStartTemp = wks.cell(XLCellReference(holdTmpStartRow, listCol)).value();
                if ((row >= holdTmpStartRow + 150) && (fabs(holdTmpEndIndex - holdTmpStartTemp) >= 3)) {
                    holdTmpEndRow = row;
                    double endTmp2 = wks.cell(XLCellReference(holdTmpEndRow, listCol)).value();
                    qDebug() << "保温段结束行:" << holdTmpEndRow << "结束温度:" << endTmp2;
                }
            }
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// 升温段 – 开始温度匹配
// ─────────────────────────────────────────────────────────────────────────────
double CalXLSX::getRisenStartTmp(MainWidget* mainWidget, double risenStartTempValue)
{
    auto wks = doc.workbook().worksheet(1);
    int listStartRow = startRow;
    int channelNum = mainWidget->getThermocoupleNum();
    QString tcName = "TC " + QString::number(channelNum);

    int listCol = findColumnByName(tcName);
    if (listCol == -1) { qDebug() << "未找到" << tcName; return 0.0; }

    if (!(wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Float
       || wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Integer))
        listStartRow += 2;

    cellValue_risenRowIndex1 = wks.cell(XLCellReference(listStartRow, listCol)).value();

    double minDiff = std::numeric_limits<double>::max();
    int    risenStartTmpRow = -1;
    double risenStartTmp   = 0.0;
    int    endRow = (holdTmpStartRow > 0) ? holdTmpStartRow : rowCount;

    for (int row = listStartRow; row <= endRow; row++) {
        double v = wks.cell(XLCellReference(row, listCol)).value();
        if (v == 0.0) break;
        double diff = fabs(v - risenStartTempValue);
        if (diff < minDiff) { minDiff = diff; risenStartTmpRow = row; risenStartTmp = v; }
    }

    if (risenStartTmpRow != -1) {
        qDebug() << "升温段开始温度:" << risenStartTmp << "在" << risenStartTmpRow << "行";
        risenMinRate_tmpDiff      = fabs(risenStartTmp - cellValue_risenRowIndex1);
        risenMinRate_timeInterval = getTimeInterval() * fabs(risenStartTmpRow - listStartRow);
        risenMinRate = (risenMinRate_timeInterval > 0)
            ? fabs(risenMinRate_tmpDiff / risenMinRate_timeInterval) : 0.0;
        qDebug() << "升温段最小速率:" << risenMinRate;
        return risenStartTmp;
    }
    return 0.0;
}

// ─────────────────────────────────────────────────────────────────────────────
// 升温段 – 结束温度匹配
// ─────────────────────────────────────────────────────────────────────────────
double CalXLSX::getRisenEndTmp(MainWidget* mainWidget, double risenEndTempValue)
{
    auto wks = doc.workbook().worksheet(1);
    int listStartRow = startRow;
    int channelNum = mainWidget->getThermocoupleNum();
    QString tcName = "TC " + QString::number(channelNum);

    int listCol = findColumnByName(tcName);
    if (listCol == -1) { qDebug() << "未找到" << tcName; return 0.0; }

    if (!(wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Float
       || wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Integer))
        listStartRow += 2;

    double minDiff = std::numeric_limits<double>::max();
    int    risenEndTmpRow = -1;
    double risenEndTmp   = 0.0;

    for (int row = listStartRow; row <= rowCount; row++) {
        double v = wks.cell(XLCellReference(row, listCol)).value();
        if (v == 0.0) break;
        double diff = fabs(v - risenEndTempValue);
        if (diff < minDiff) { minDiff = diff; risenEndTmpRow = row; risenEndTmp = v; }
    }

    if (risenEndTmpRow != -1) {
        qDebug() << "升温段结束温度:" << risenEndTmp << "在" << risenEndTmpRow << "行";
        risenMaxRate_tmpDiff      = fabs(risenEndTmp - cellValue_risenRowIndex1);
        risenMaxRate_timeInterval = getTimeInterval() * fabs(risenEndTmpRow - listStartRow);
        risenMaxRate = (risenMaxRate_timeInterval > 0)
            ? fabs(risenMaxRate_tmpDiff / risenMaxRate_timeInterval) : 0.0;
        qDebug() << "升温段最大速率:" << risenMaxRate;
        return risenEndTmp;
    }
    return 0.0;
}

// ─────────────────────────────────────────────────────────────────────────────
// 保温段 – 开始/结束温度匹配
// ─────────────────────────────────────────────────────────────────────────────
double CalXLSX::getHoldStartTmp(MainWidget* mainWidget, double holdStartTempValue)
{
    auto wks = doc.workbook().worksheet(1);
    int listStartRow = startRow;
    int channelNum = mainWidget->getThermocoupleNum();
    QString tcName = "TC " + QString::number(channelNum);

    int listCol = findColumnByName(tcName);
    if (listCol == -1) { qDebug() << "未找到" << tcName; return 0.0; }
    if (holdTmpStartRow == -1 || holdTmpEndRow == -1) { qDebug() << "保温段未确定"; return 0.0; }

    if (!(wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Float
       || wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Integer))
        listStartRow += 2;

    double minDiff = std::numeric_limits<double>::max();
    double holdStartTmp = 0.0;

    for (int row = holdTmpStartRow; row <= holdTmpEndRow; row++) {
        double v = wks.cell(XLCellReference(row, listCol)).value();
        if (v == 0.0) break;
        double diff = fabs(v - holdStartTempValue);
        if (diff < minDiff) { minDiff = diff; holdStartTmp = v; }
    }
    qDebug() << "保温段开始温度:" << holdStartTmp;
    return holdStartTmp;
}

double CalXLSX::getHoldEndTmp(MainWidget* mainWidget, double holdEndTempValue)
{
    auto wks = doc.workbook().worksheet(1);
    int listStartRow = startRow;
    int channelNum = mainWidget->getThermocoupleNum();
    QString tcName = "TC " + QString::number(channelNum);

    int listCol = findColumnByName(tcName);
    if (listCol == -1) { qDebug() << "未找到" << tcName; return 0.0; }
    if (holdTmpStartRow == -1 || holdTmpEndRow == -1) { qDebug() << "保温段未确定"; return 0.0; }

    if (!(wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Float
       || wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Integer))
        listStartRow += 2;

    double minDiff = std::numeric_limits<double>::max();
    double holdEndTmp = 0.0;

    for (int row = holdTmpStartRow; row <= holdTmpEndRow; row++) {
        double v = wks.cell(XLCellReference(row, listCol)).value();
        if (v == 0.0) break;
        double diff = fabs(v - holdEndTempValue);
        if (diff < minDiff) { minDiff = diff; holdEndTmp = v; }
    }
    qDebug() << "保温段结束温度:" << holdEndTmp;
    return holdEndTmp;
}

// ─────────────────────────────────────────────────────────────────────────────
// 降温段 – 开始/结束温度匹配
// ─────────────────────────────────────────────────────────────────────────────
double CalXLSX::getReduceStartTmp(MainWidget* mainWidget, double reduceStartTempValue)
{
    auto wks = doc.workbook().worksheet(1);
    int listStartRow = startRow;
    int channelNum = mainWidget->getThermocoupleNum();
    QString tcName = "TC " + QString::number(channelNum);

    int listCol = findColumnByName(tcName);
    if (listCol == -1) { qDebug() << "未找到" << tcName; return 0.0; }
    if (holdTmpEndRow == -1) { qDebug() << "保温段结束行未确定"; return 0.0; }

    if (!(wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Float
       || wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Integer))
        listStartRow += 2;

    cellValue_risenRowIndex1 = wks.cell(XLCellReference(holdTmpEndRow, listCol)).value();

    double minDiff = std::numeric_limits<double>::max();
    int    reduceStartTmpRow = -1;
    double reduceStartTmp   = 0.0;

    for (int row = holdTmpEndRow; row <= rowCount; row++) {
        double v = wks.cell(XLCellReference(row, listCol)).value();
        if (v == 0.0) break;
        double diff = fabs(v - reduceStartTempValue);
        if (diff < minDiff) { minDiff = diff; reduceStartTmpRow = row; reduceStartTmp = v; }
    }

    if (reduceStartTmpRow != -1) {
        qDebug() << "降温段开始温度:" << reduceStartTmp << "在" << reduceStartTmpRow << "行";
        reduceMaxRate_tmpDiff      = fabs(reduceStartTmp - cellValue_risenRowIndex1);
        reduceMaxRate_timeInterval = getTimeInterval() * fabs(reduceStartTmpRow - holdTmpEndRow);
        reduceMaxRate = (reduceMaxRate_timeInterval > 0)
            ? fabs(reduceMaxRate_tmpDiff / reduceMaxRate_timeInterval) : 0.0;
        qDebug() << "降温段最大速率:" << reduceMaxRate;
        return reduceStartTmp;
    }
    return 0.0;
}

double CalXLSX::getReduceEndTmp(MainWidget* mainWidget, double reduceEndTempValue)
{
    auto wks = doc.workbook().worksheet(1);
    int listStartRow = startRow;
    int channelNum = mainWidget->getThermocoupleNum();
    QString tcName = "TC " + QString::number(channelNum);

    int listCol = findColumnByName(tcName);
    if (listCol == -1) { qDebug() << "未找到" << tcName; return 0.0; }
    if (holdTmpEndRow == -1) { qDebug() << "保温段结束行未确定"; return 0.0; }

    if (!(wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Float
       || wks.cell(XLCellReference(listStartRow, listCol)).value().type() == XLValueType::Integer))
        listStartRow += 2;

    cellValue_risenRowIndex1 = wks.cell(XLCellReference(holdTmpEndRow, listCol)).value();

    double minDiff = std::numeric_limits<double>::max();
    int    reduceEndTmpRow = -1;
    double reduceEndTmp   = 0.0;

    for (int row = holdTmpEndRow; row <= rowCount; row++) {
        double v = wks.cell(XLCellReference(row, listCol)).value();
        if (v == 0.0) break;
        double diff = fabs(v - reduceEndTempValue);
        if (diff < minDiff) { minDiff = diff; reduceEndTmpRow = row; reduceEndTmp = v; }
    }

    if (reduceEndTmpRow != -1) {
        qDebug() << "降温段结束温度:" << reduceEndTmp << "在" << reduceEndTmpRow << "行";
        reduceMinRate_tmpDiff      = fabs(reduceEndTmp - cellValue_risenRowIndex1);
        reduceMinRate_timeInterval = getTimeInterval() * fabs(reduceEndTmpRow - holdTmpEndRow);
        reduceMinRate = (reduceMinRate_timeInterval > 0)
            ? fabs(reduceMinRate_tmpDiff / reduceMinRate_timeInterval) : 0.0;
        qDebug() << "降温段最小速率:" << reduceMinRate;
        return reduceEndTmp;
    }
    return 0.0;
}

// ─────────────────────────────────────────────────────────────────────────────
// 速率读取器
// ─────────────────────────────────────────────────────────────────────────────
double CalXLSX::getRisenMinRate()  { return risenMinRate;  }
double CalXLSX::getRisenMaxRate()  { return risenMaxRate;  }
double CalXLSX::getReduceMinRate() { return reduceMinRate; }
double CalXLSX::getReduceMaxRate() { return reduceMaxRate; }
