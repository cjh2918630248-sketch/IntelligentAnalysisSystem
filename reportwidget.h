#ifndef REPORTWIDGET_H
#define REPORTWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QScrollArea>
#include <QPixmap>
#include <QImage>
#include <QFileDialog>
#include <QMessageBox>

class DocxWriter;

class ReportWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ReportWidget(QWidget* parent = nullptr);
    ~ReportWidget() override = default;

private slots:
    void on_btnGenerate_clicked();
    void insertImageForSection(int sectionIndex);

private:
    void setupUI();
    void setupHeaderArea(QVBoxLayout* mainLayout);
    void setupSectionArea(QVBoxLayout* mainLayout);

    // ── 报告头部字段 ──
    QLineEdit* editFileName  = nullptr;  // 文件名
    QLineEdit* editApprover  = nullptr;  // 批准
    QLineEdit* editReviewer  = nullptr;  // 审核
    QLineEdit* editChecker   = nullptr;  // 校对
    QLineEdit* editAuthor    = nullptr;  // 编制

    // ── 6个正文板块 ──
    // 每个板块: QTextEdit(文本) + QLabel(图片预览) + QImage(原图)
    struct Section {
        QString   title;
        QTextEdit* textEdit  = nullptr;
        QLabel*    imgLabel  = nullptr;  // 缩略图显示
        QImage     image;                // 原始图像
        bool       hasImage  = false;
    };
    QVector<Section> sections;

    QPushButton* btnGenerate = nullptr;
};

#endif // REPORTWIDGET_H
