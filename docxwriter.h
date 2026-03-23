#ifndef DOCXWRITER_H
#define DOCXWRITER_H

#include <QString>
#include <QList>
#include <QImage>
#include <QByteArray>

/**
 * DocxWriter
 * 纯 C++ 实现的 .docx 文档生成器。
 * 内部使用 ZIP STORE 格式（无压缩）打包 OOXML XML，无任何第三方依赖。
 */
class DocxWriter
{
public:
    struct HeaderInfo {
        QString fileName;
        QString approver;
        QString reviewer;
        QString checker;
        QString author;
    };

    struct Section {
        QString title;
        QString content;
        QImage  image;
        bool    hasImage = false;
    };

    bool write(const QString& filePath,
               const HeaderInfo& header,
               const QList<Section>& sections);

private:
    // ── OOXML 生成 ──
    QByteArray buildContentTypes(int imageCount);
    QByteArray buildRels();
    QByteArray buildDocumentRels(int imageCount);
    QByteArray buildSettings();
    QByteArray buildStyles();
    QByteArray buildDocument(const HeaderInfo& header,
                              const QList<Section>& sections,
                              int imageCount);

    // XML helper
    static QString xmlEscape(const QString& s);
    static QString wrapParagraph(const QString& text, bool bold = false,
                                  int fontSize = 24, const QString& align = "left");
    static QString wrapImage(int imageIdx, int widthEmu, int heightEmu);

    // ── ZIP STORE 实现 ──
    struct ZipEntry {
        QString    name;
        QByteArray data;
        quint32    crc32;
        quint32    offset;
    };

    bool  zipOpen(const QString& path);
    bool  zipAddFile(const QString& entryName, const QByteArray& data);
    bool  zipClose();

    static quint32 calcCrc32(const QByteArray& data);
    static void    writeLE16(QByteArray& buf, quint16 v);
    static void    writeLE32(QByteArray& buf, quint32 v);

    QList<ZipEntry> zipEntries;
    QString         zipPath;
};

#endif // DOCXWRITER_H
