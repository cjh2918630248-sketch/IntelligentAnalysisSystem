#ifndef LOADINGWIDGET_H
#define LOADINGWIDGET_H

#include <QWidget>
#include <QProgressBar>
#include <QLabel>
#include <QScreen>
#include <QApplication>
#include <QVBoxLayout>

class LoadingWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LoadingWidget(QWidget* parent = nullptr);

    // percent: 0-100   status: 状态文字（可选）
    void setProgress(int percent, const QString& status = "");

private:
    QProgressBar* m_bar    = nullptr;
    QLabel*       m_pctLbl = nullptr;
    QLabel*       m_stsLbl = nullptr;
};

#endif // LOADINGWIDGET_H
