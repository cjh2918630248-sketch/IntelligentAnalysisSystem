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
#include <QSqlQuery>

class DocxWriter;

class ReportWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ReportWidget(QWidget* parent = nullptr);
    ~ReportWidget() override = default;

    // 乙方模式：设置提交者用户名，切换按钮文字并启用数据库提交
    void setupPartyBMode(const QString& username);

private slots:
    void on_btnGenerate_clicked();
    void on_btnSubmit_clicked();        // 乙方：提交到数据库
    void insertImageForSection(int sectionIndex);

private:
    void setupUI();
    void setupHeaderArea(QVBoxLayout* mainLayout);
    void setupSectionArea(QVBoxLayout* mainLayout);

    // ── 报告头部字段 ──
    QLineEdit* editFileName  = nullptr;
    QLineEdit* editApprover  = nullptr;
    QLineEdit* editReviewer  = nullptr;
    QLineEdit* editChecker   = nullptr;
    QLineEdit* editAuthor    = nullptr;

    // ── 6个正文板块 ──
    struct Section {
        QString    title;
        QTextEdit* textEdit = nullptr;
        QLabel*    imgLabel = nullptr;
        QImage     image;
        bool       hasImage = false;
    };
    QVector<Section> sections;

    QPushButton* btnGenerate = nullptr;
    QPushButton* btnSubmit   = nullptr;  // 乙方提交按钮（默认隐藏）

    QString m_submitter;   // 乙方登录用户名
};

#endif // REPORTWIDGET_H
