#include "reportwidget.h"
#include "docxwriter.h"

#include <QCoreApplication>
#include <QDir>
#include <QDateTime>
#include <QRegularExpression>

ReportWidget::ReportWidget(QWidget* parent)
    : QWidget(parent)
{
    setWindowTitle("查看报表 - 热分布计划");
    setWindowFlags(Qt::Window);
    resize(780, 900);
    setupUI();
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

    // 生成报表按钮
    btnGenerate = new QPushButton("生成报表 (Word文档)");
    btnGenerate->setMinimumHeight(40);
    btnGenerate->setStyleSheet(
        "QPushButton { background-color:#1a73e8; color:white; font-size:14px;"
        " border-radius:6px; padding:6px 24px; }"
        "QPushButton:hover { background-color:#1558b0; }");
    connect(btnGenerate, &QPushButton::clicked, this, &ReportWidget::on_btnGenerate_clicked);
    mainLayout->addWidget(btnGenerate);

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
    // 收集头部信息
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

    // 收集板块内容
    QList<DocxWriter::Section> docSections;
    for (const auto& sec : sections) {
        DocxWriter::Section ds;
        ds.title    = sec.title;
        ds.content  = sec.textEdit ? sec.textEdit->toPlainText() : "";
        ds.image    = sec.image;
        ds.hasImage = sec.hasImage;
        docSections << ds;
    }

    // 输出路径：程序所在目录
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
