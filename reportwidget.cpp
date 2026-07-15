#include "reportwidget.h"
#include "docxwriter.h"
#include "databasemanager.h"

#include <QCoreApplication>
#include <QDir>
#include <QDateTime>
#include <QRegularExpression>
#include <QSet>
#include <QBuffer>
#include <QSqlError>

ReportWidget::ReportWidget(QWidget* parent)
    : QWidget(parent)
{
    setWindowTitle("提交报表 - 热分布计划");
    setWindowFlags(Qt::Window);
    resize(780, 900);
    setupUI();
}

// ─────────────────────────────────────────────────────────────────────────────
// 乙方模式：显示"提交报表"按钮，记录提交者
// ─────────────────────────────────────────────────────────────────────────────
void ReportWidget::setupPartyBMode(const QString& username)
{
    m_submitter = username;
    if (btnSubmit) {
        btnSubmit->setVisible(true);
    }
    setWindowTitle(QString("提交报表 - %1").arg(username));
}

// ─────────────────────────────────────────────────────────────────────────────
// 构建 UI
// ─────────────────────────────────────────────────────────────────────────────
void ReportWidget::setupUI()
{
    QVBoxLayout* outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->setSpacing(0);

    // 可滚动内容区
    QScrollArea* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    QWidget* content = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(content);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    mainLayout->setSpacing(14);

    // 标题
    QLabel* titleLabel = new QLabel("热分布计划报表");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size:18px; font-weight:bold; padding:8px;");
    mainLayout->addWidget(titleLabel);

    setupHeaderArea(mainLayout);
    setupSectionArea(mainLayout);

    // 按钮行
    QHBoxLayout* btnRow = new QHBoxLayout();
    btnRow->setSpacing(10);

    // 生成 Word 文档按钮（始终可见）
    btnGenerate = new QPushButton("生成报表 (Word文档)");
    btnGenerate->setMinimumHeight(40);
    btnGenerate->setStyleSheet(
        "QPushButton { background-color:#1a73e8; color:white; font-size:14px;"
        " border-radius:6px; padding:6px 24px; }"
        "QPushButton:hover { background-color:#1558b0; }");
    connect(btnGenerate, &QPushButton::clicked, this, &ReportWidget::on_btnGenerate_clicked);
    btnRow->addWidget(btnGenerate);

    // 提交到系统按钮（乙方模式时才可见）
    btnSubmit = new QPushButton("提交报表到系统");
    btnSubmit->setMinimumHeight(40);
    btnSubmit->setVisible(false);
    btnSubmit->setStyleSheet(
        "QPushButton { background-color:#10B981; color:white; font-size:14px;"
        " border-radius:6px; padding:6px 24px; }"
        "QPushButton:hover { background-color:#059669; }");
    connect(btnSubmit, &QPushButton::clicked, this, &ReportWidget::on_btnSubmit_clicked);
    btnRow->addWidget(btnSubmit);

    mainLayout->addLayout(btnRow);

    scroll->setWidget(content);
    outerLayout->addWidget(scroll);
}

// ─────────────────────────────────────────────────────────────────────────────
// 头部：文件名、批准、审核、校对、编制
// ─────────────────────────────────────────────────────────────────────────────
void ReportWidget::setupHeaderArea(QVBoxLayout* mainLayout)
{
    QGroupBox* box = new QGroupBox("文档信息");
    box->setStyleSheet("QGroupBox { font-weight:bold; }");
    QGridLayout* grid = new QGridLayout(box);
    grid->setSpacing(8);

    struct Field { QString label; QLineEdit** ptr; };
    QList<Field> fields = {
        {"文件名：", &editFileName},
        {"批  准：", &editApprover},
        {"审  核：", &editReviewer},
        {"校  对：", &editChecker},
        {"编  制：", &editAuthor},
    };

    for (int i = 0; i < fields.size(); ++i) {
        QLabel* lbl = new QLabel(fields[i].label);
        lbl->setMinimumWidth(65);
        *fields[i].ptr = new QLineEdit();
        (*fields[i].ptr)->setPlaceholderText("请输入...");
        grid->addWidget(lbl,             i, 0);
        grid->addWidget(*fields[i].ptr,  i, 1);
    }

    mainLayout->addWidget(box);
}

// ─────────────────────────────────────────────────────────────────────────────
// 正文六个板块
// ─────────────────────────────────────────────────────────────────────────────
void ReportWidget::setupSectionArea(QVBoxLayout* mainLayout)
{
    QStringList sectionNames = {
        "范围",
        "使用的文件",
        "零件清单",
        "工装信息",
        "代表工装热电偶布置图",
        "工装尺寸示意图"
    };

    // 前4个板块：只需文字；后2个板块：文字+图片
    QSet<int> imageSections = {4, 5};

    sections.resize(sectionNames.size());
    for (int i = 0; i < sectionNames.size(); ++i) {
        sections[i].title = sectionNames[i];

        QGroupBox* box = new QGroupBox(sectionNames[i]);
        box->setStyleSheet("QGroupBox { font-weight:bold; }");
        QVBoxLayout* vl = new QVBoxLayout(box);
        vl->setSpacing(6);

        // 文本输入
        sections[i].textEdit = new QTextEdit();
        sections[i].textEdit->setPlaceholderText(
            QString("请在此输入「%1」的内容...").arg(sectionNames[i]));
        sections[i].textEdit->setMinimumHeight(80);
        vl->addWidget(sections[i].textEdit);

        // 图片区（仅图片板块）
        if (imageSections.contains(i)) {
            QHBoxLayout* imgRow = new QHBoxLayout();

            sections[i].imgLabel = new QLabel("（未插入图片）");
            sections[i].imgLabel->setAlignment(Qt::AlignCenter);
            sections[i].imgLabel->setMinimumSize(200, 150);
            sections[i].imgLabel->setMaximumSize(300, 200);
            sections[i].imgLabel->setStyleSheet(
                "border:1px dashed #aaa; background:#f8f8f8; color:#888;");

            QPushButton* btnImg = new QPushButton("插入图片");
            btnImg->setMaximumWidth(90);
            btnImg->setStyleSheet("QPushButton { padding:4px 10px; }");

            int capturedIdx = i;
            connect(btnImg, &QPushButton::clicked, this, [=]() {
                insertImageForSection(capturedIdx);
            });

            imgRow->addWidget(sections[i].imgLabel);
            imgRow->addWidget(btnImg);
            imgRow->addStretch();
            vl->addLayout(imgRow);
        }

        mainLayout->addWidget(box);
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// 插入图片
// ─────────────────────────────────────────────────────────────────────────────
void ReportWidget::insertImageForSection(int idx)
{
    QString path = QFileDialog::getOpenFileName(
        this, "选择图片", QDir::homePath(),
        "图片文件 (*.png *.jpg *.jpeg *.bmp *.gif)");
    if (path.isEmpty()) return;

    QImage img(path);
    if (img.isNull()) {
        QMessageBox::warning(this, "错误", "无法读取图片文件");
        return;
    }

    sections[idx].image    = img;
    sections[idx].hasImage = true;

    // 更新缩略图预览
    if (sections[idx].imgLabel) {
        QPixmap pix = QPixmap::fromImage(img).scaled(
            sections[idx].imgLabel->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation);
        sections[idx].imgLabel->setPixmap(pix);
        sections[idx].imgLabel->setText("");
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// 生成报表
// ─────────────────────────────────────────────────────────────────────────────
void ReportWidget::on_btnGenerate_clicked()
{
    DocxWriter::HeaderInfo header;
    header.fileName = editFileName ? editFileName->text().trimmed() : "";
    header.approver = editApprover ? editApprover->text().trimmed() : "";
    header.reviewer = editReviewer ? editReviewer->text().trimmed() : "";
    header.checker  = editChecker  ? editChecker->text().trimmed()  : "";
    header.author   = editAuthor   ? editAuthor->text().trimmed()   : "";

    if (header.fileName.isEmpty()) {
        QMessageBox::warning(this, "提示", "请填写文件名后再生成报表");
        return;
    }

    QList<DocxWriter::Section> docSections;
    for (const auto& sec : sections) {
        DocxWriter::Section ds;
        ds.title    = sec.title;
        ds.content  = sec.textEdit ? sec.textEdit->toPlainText() : "";
        ds.image    = sec.image;
        ds.hasImage = sec.hasImage;
        docSections << ds;
    }

    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString safeFileName = header.fileName;
    safeFileName.replace(QRegularExpression("[\\\\/:*?\"<>|]"), "_");
    QString outputPath = QCoreApplication::applicationDirPath()
                       + "/" + safeFileName + "_热分布计划_" + timestamp + ".docx";

    DocxWriter writer;
    bool ok = writer.write(outputPath, header, docSections);

    if (ok) {
        QMessageBox::information(this, "成功",
            QString("报表已生成：\n%1").arg(outputPath));
    } else {
        QMessageBox::critical(this, "失败",
            QString("报表生成失败，请检查目录权限。\n路径：%1").arg(outputPath));
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// 乙方：提交报表到 MySQL 数据库
// ─────────────────────────────────────────────────────────────────────────────
void ReportWidget::on_btnSubmit_clicked()
{
    QString fileName = editFileName ? editFileName->text().trimmed() : "";
    if (fileName.isEmpty()) {
        QMessageBox::warning(this, "提示", "请填写文件名后再提交报表");
        return;
    }

    if (!DatabaseManager::isConnected()) {
        QMessageBox::critical(this, "错误", "数据库未连接，无法提交报表。");
        return;
    }

    // 将图片转为 QByteArray (PNG)
    auto imageToBytes = [](const QImage& img) -> QByteArray {
        if (img.isNull()) return {};
        QByteArray ba;
        QBuffer buf(&ba);
        buf.open(QIODevice::WriteOnly);
        img.save(&buf, "PNG");
        return ba;
    };

    QSqlQuery q(DatabaseManager::database());
    q.prepare(
        "INSERT INTO reports "
        "(file_name, approver, reviewer, checker, author, "
        " sec1_content, sec2_content, sec3_content, sec4_content, "
        " sec5_content, sec6_content, sec5_image, sec6_image, "
        " submitted_by) "
        "VALUES "
        "(:fn, :ap, :rv, :ck, :au, "
        " :s1, :s2, :s3, :s4, :s5, :s6, :i5, :i6, :sb)");

    q.bindValue(":fn", fileName);
    q.bindValue(":ap", editApprover ? editApprover->text().trimmed() : "");
    q.bindValue(":rv", editReviewer ? editReviewer->text().trimmed() : "");
    q.bindValue(":ck", editChecker  ? editChecker->text().trimmed()  : "");
    q.bindValue(":au", editAuthor   ? editAuthor->text().trimmed()   : "");

    for (int i = 0; i < 6 && i < sections.size(); ++i) {
        QString key = QString(":s%1").arg(i + 1);
        q.bindValue(key, sections[i].textEdit
                        ? sections[i].textEdit->toPlainText() : "");
    }
    q.bindValue(":i5", sections.size() > 4 ? imageToBytes(sections[4].image) : QByteArray());
    q.bindValue(":i6", sections.size() > 5 ? imageToBytes(sections[5].image) : QByteArray());
    q.bindValue(":sb", m_submitter);

    if (q.exec()) {
        QMessageBox::information(this, "提交成功",
            "报表已成功提交到系统，等待甲方审核。");
    } else {
        QMessageBox::critical(this, "提交失败",
            "数据库写入失败：\n" + q.lastError().text());
    }
}
