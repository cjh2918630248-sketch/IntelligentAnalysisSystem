#include "loginwidget.h"
#include <QApplication>

// ─────────────────────────────────────────────────────────────────────────────
// 全局现代样式表（蓝灰主题 / Slate-Blue Design System）
// ─────────────────────────────────────────────────────────────────────────────
static const char* kAppStyleSheet = R"(

/* ── 基础字体与颜色 ──────────────────────────────── */
QWidget {
    font-family: "Microsoft YaHei UI", "Segoe UI", "PingFang SC", sans-serif;
    font-size: 12px;
    color: #1E293B;
    background-color: #F1F5F9;
}

/* ── 顶层窗口 ──────────────────────────────────── */
QDialog {
    background-color: #F8FAFC;
}

/* ── 按钮（主色：蓝） ─────────────────────────── */
QPushButton {
    background-color: #3B82F6;
    color: #FFFFFF;
    border: none;
    border-radius: 5px;
    padding: 5px 14px;
    font-size: 12px;
    font-weight: 500;
    min-height: 24px;
}
QPushButton:hover    { background-color: #2563EB; }
QPushButton:pressed  { background-color: #1D4ED8; }
QPushButton:disabled { background-color: #94A3B8; color: #E2E8F0; }

/* Quit 按钮 → 红色 */
QPushButton#btnQuit        { background-color: #EF4444; }
QPushButton#btnQuit:hover  { background-color: #DC2626; }

/* Select 按钮 → 绿色 */
QPushButton#btnSelect       { background-color: #10B981; }
QPushButton#btnSelect:hover { background-color: #059669; }

/* Save / Clear 按钮 → 灰色次要 */
QPushButton#btnSave, QPushButton#btnClear {
    background-color: #64748B;
}
QPushButton#btnSave:hover, QPushButton#btnClear:hover {
    background-color: #475569;
}

/* 查看报表 → 紫色 */
QPushButton#btnReport       { background-color: #7C3AED; }
QPushButton#btnReport:hover { background-color: #6D28D9; }

/* 隐藏图表 → 石板灰 */
QPushButton#hideChartBtn       { background-color: #94A3B8; }
QPushButton#hideChartBtn:hover { background-color: #64748B; }

/* 小型 +/- 按钮 */
QPushButton#btnAddThermocouple,
QPushButton#btnRemoveThermocouple,
QPushButton#btnAddRisenTmp,
QPushButton#btnRemoveRisenTmp,
QPushButton#btnAddHoldTmp,
QPushButton#btnRemoveHoldTmp,
QPushButton#btnAddReduceTmp,
QPushButton#btnRemoveReduceTmp {
    background-color: #64748B;
    border-radius: 4px;
    padding: 2px 5px;
    font-size: 14px;
    font-weight: bold;
    min-width: 20px;
    min-height: 20px;
}
QPushButton#btnAddThermocouple:hover,
QPushButton#btnAddRisenTmp:hover,
QPushButton#btnAddHoldTmp:hover,
QPushButton#btnAddReduceTmp:hover {
    background-color: #10B981;
}
QPushButton#btnRemoveThermocouple:hover,
QPushButton#btnRemoveRisenTmp:hover,
QPushButton#btnRemoveHoldTmp:hover,
QPushButton#btnRemoveReduceTmp:hover {
    background-color: #EF4444;
}

/* ── 输入框 ─────────────────────────────────────── */
QLineEdit {
    background-color: #FFFFFF;
    border: 1.5px solid #CBD5E1;
    border-radius: 5px;
    padding: 4px 8px;
    color: #0F172A;
    selection-background-color: #DBEAFE;
}
QLineEdit:hover  { border-color: #94A3B8; }
QLineEdit:focus  { border-color: #3B82F6; background-color: #FAFEFF; }

/* ── 多行文本框 ──────────────────────────────────── */
QTextEdit {
    background-color: #FFFFFF;
    border: 1.5px solid #CBD5E1;
    border-radius: 6px;
    padding: 6px;
    color: #0F172A;
}
QTextEdit:focus { border-color: #3B82F6; }

/* ── 标签 ────────────────────────────────────────── */
QLabel {
    background-color: transparent;
    color: #334155;
}

/* ── 滚动区域 ────────────────────────────────────── */
QScrollArea {
    background-color: #FFFFFF;
    border: 1px solid #E2E8F0;
    border-radius: 6px;
}
QScrollArea > QWidget > QWidget {
    background-color: #FFFFFF;
}

/* ── 滚动条（纤细现代风） ─────────────────────────── */
QScrollBar:vertical {
    background: #F1F5F9;
    width: 8px;
    border-radius: 4px;
    margin: 2px 0;
}
QScrollBar::handle:vertical {
    background: #CBD5E1;
    border-radius: 4px;
    min-height: 24px;
}
QScrollBar::handle:vertical:hover  { background: #94A3B8; }
QScrollBar::add-line:vertical,
QScrollBar::sub-line:vertical      { height: 0; }
QScrollBar::add-page:vertical,
QScrollBar::sub-page:vertical      { background: transparent; }

QScrollBar:horizontal {
    background: #F1F5F9;
    height: 8px;
    border-radius: 4px;
    margin: 0 2px;
}
QScrollBar::handle:horizontal {
    background: #CBD5E1;
    border-radius: 4px;
    min-width: 24px;
}
QScrollBar::handle:horizontal:hover { background: #94A3B8; }
QScrollBar::add-line:horizontal,
QScrollBar::sub-line:horizontal     { width: 0; }
QScrollBar::add-page:horizontal,
QScrollBar::sub-page:horizontal     { background: transparent; }

/* ── 表格 ────────────────────────────────────────── */
QTableWidget {
    background-color: #FFFFFF;
    alternate-background-color: #F8FAFF;
    border: 1px solid #E2E8F0;
    border-radius: 6px;
    gridline-color: #F1F5F9;
    color: #1E293B;
}
QTableWidget::item {
    padding: 3px 6px;
    border: none;
}
QTableWidget::item:selected {
    background-color: #DBEAFE;
    color: #1E40AF;
}
QHeaderView::section {
    background-color: #EFF6FF;
    color: #1E40AF;
    font-weight: 600;
    font-size: 12px;
    padding: 5px 8px;
    border: none;
    border-right: 1px solid #BFDBFE;
    border-bottom: 2px solid #BFDBFE;
}
QHeaderView::section:last  { border-right: none; }
QHeaderView::section:hover { background-color: #DBEAFE; }

/* ── 分组框 ──────────────────────────────────────── */
QGroupBox {
    background-color: #FFFFFF;
    border: 1.5px solid #E2E8F0;
    border-radius: 8px;
    margin-top: 14px;
    padding: 12px 8px 8px 8px;
    font-weight: bold;
}
QGroupBox::title {
    subcontrol-origin: margin;
    subcontrol-position: top left;
    padding: 0 6px;
    color: #2563EB;
    background-color: #FFFFFF;
    border-radius: 3px;
    font-size: 12px;
}

/* ── 进度条 ──────────────────────────────────────── */
QProgressBar {
    border: none;
    background-color: #E2E8F0;
    border-radius: 5px;
    height: 10px;
    text-align: center;
    color: transparent;
}
QProgressBar::chunk {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
        stop:0 #2563EB, stop:0.5 #6366F1, stop:1 #8B5CF6);
    border-radius: 5px;
}

/* ── 工具提示 ────────────────────────────────────── */
QToolTip {
    background-color: #1E293B;
    color: #F8FAFC;
    border: none;
    border-radius: 4px;
    padding: 4px 8px;
    font-size: 11px;
    opacity: 220;
}

)";

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 应用全局样式表
    a.setStyleSheet(kAppStyleSheet);

    LoginWidget loginWidget;
    loginWidget.show();

    return a.exec();
}
