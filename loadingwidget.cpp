#include "loadingwidget.h"

LoadingWidget::LoadingWidget(QWidget* parent)
    : QWidget(parent,
              Qt::Dialog | Qt::WindowTitleHint | Qt::CustomizeWindowHint)
{
    setWindowTitle("航空复合材料智能固化处理系统");
    setFixedSize(460, 210);

    // 居中显示
    if (QScreen* scr = QApplication::primaryScreen()) {
        QRect sg = scr->availableGeometry();
        move(sg.center() - rect().center());
    }

    setStyleSheet(R"(
        QWidget {
            background-color: #FFFFFF;
            font-family: "Microsoft YaHei UI", "Segoe UI", sans-serif;
        }
    )");

    QVBoxLayout* vl = new QVBoxLayout(this);
    vl->setContentsMargins(36, 28, 36, 28);
    vl->setSpacing(10);

    // ── 图标行（飞机 + 标题）
    QLabel* iconLbl = new QLabel("✈");
    iconLbl->setAlignment(Qt::AlignCenter);
    iconLbl->setStyleSheet("font-size:32px; color:#2563EB; background:transparent;");

    QLabel* titleLbl = new QLabel("航空复合材料智能固化处理系统");
    titleLbl->setAlignment(Qt::AlignCenter);
    titleLbl->setStyleSheet(
        "font-size:15px; font-weight:bold; color:#0F172A; background:transparent;");

    // ── 进度条
    m_bar = new QProgressBar();
    m_bar->setRange(0, 100);
    m_bar->setValue(0);
    m_bar->setTextVisible(false);
    m_bar->setFixedHeight(12);
    m_bar->setStyleSheet(R"(
        QProgressBar {
            border: none;
            background-color: #E2E8F0;
            border-radius: 6px;
        }
        QProgressBar::chunk {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                stop:0 #2563EB, stop:0.6 #6366F1, stop:1 #8B5CF6);
            border-radius: 6px;
        }
    )");

    // ── 百分比 + 状态文字（同一行）
    QHBoxLayout* infoRow = new QHBoxLayout();
    infoRow->setContentsMargins(0, 0, 0, 0);

    m_stsLbl = new QLabel("正在初始化...");
    m_stsLbl->setStyleSheet("font-size:12px; color:#64748B; background:transparent;");

    m_pctLbl = new QLabel("0%");
    m_pctLbl->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_pctLbl->setStyleSheet(
        "font-size:13px; font-weight:bold; color:#2563EB; background:transparent;");

    infoRow->addWidget(m_stsLbl, 1);
    infoRow->addWidget(m_pctLbl);

    vl->addWidget(iconLbl);
    vl->addWidget(titleLbl);
    vl->addSpacing(6);
    vl->addWidget(m_bar);
    vl->addLayout(infoRow);
}

void LoadingWidget::setProgress(int percent, const QString& status)
{
    percent = qBound(0, percent, 100);
    m_bar->setValue(percent);
    m_pctLbl->setText(QString("%1%").arg(percent));
    if (!status.isEmpty())
        m_stsLbl->setText(status);
    repaint();           // 强制立即重绘，配合 processEvents 使进度条实时更新
}
