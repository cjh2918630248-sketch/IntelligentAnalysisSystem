#include "docxwriter.h"

#include <QFile>
#include <QBuffer>
#include <QDebug>

// ─────────────────────────────────────────────────────────────────────────────
// CRC32 查找表实现（ZIP 规范要求）
// ─────────────────────────────────────────────────────────────────────────────
static quint32 s_crcTable[256];
static bool    s_crcInit = false;

static void initCrcTable()
{
    for (quint32 i = 0; i < 256; ++i) {
        quint32 c = i;
        for (int j = 0; j < 8; ++j)
            c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
        s_crcTable[i] = c;
    }
    s_crcInit = true;
}

quint32 DocxWriter::calcCrc32(const QByteArray& data)
{
    if (!s_crcInit) initCrcTable();
    quint32 crc = 0xFFFFFFFFu;
    for (unsigned char c : data)
        crc = s_crcTable[(crc ^ c) & 0xFF] ^ (crc >> 8);
    return crc ^ 0xFFFFFFFFu;
}

void DocxWriter::writeLE16(QByteArray& buf, quint16 v)
{
    buf.append(static_cast<char>(v & 0xFF));
    buf.append(static_cast<char>((v >> 8) & 0xFF));
}

void DocxWriter::writeLE32(QByteArray& buf, quint32 v)
{
    buf.append(static_cast<char>(v & 0xFF));
    buf.append(static_cast<char>((v >> 8) & 0xFF));
    buf.append(static_cast<char>((v >> 16) & 0xFF));
    buf.append(static_cast<char>((v >> 24) & 0xFF));
}

// ─────────────────────────────────────────────────────────────────────────────
// ZIP：打开（清空记录）
// ─────────────────────────────────────────────────────────────────────────────
bool DocxWriter::zipOpen(const QString& path)
{
    zipPath = path;
    zipEntries.clear();
    return true;
}

// ─────────────────────────────────────────────────────────────────────────────
// ZIP：添加文件（STORE，不压缩）
// ─────────────────────────────────────────────────────────────────────────────
bool DocxWriter::zipAddFile(const QString& entryName, const QByteArray& data)
{
    ZipEntry entry;
    entry.name   = entryName;
    entry.data   = data;
    entry.crc32  = calcCrc32(data);
    entry.offset = 0;
    zipEntries.append(entry);
    return true;
}

// ─────────────────────────────────────────────────────────────────────────────
// ZIP：关闭并写出文件
// ─────────────────────────────────────────────────────────────────────────────
bool DocxWriter::zipClose()
{
    QFile f(zipPath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        qWarning() << "DocxWriter: 无法创建文件" << zipPath;
        return false;
    }

    QByteArray fileData;

    // ── 写入每个文件的 Local File Header + 数据 ──
    for (auto& entry : zipEntries) {
        entry.offset = static_cast<quint32>(fileData.size());

        QByteArray nameBytes = entry.name.toUtf8();
        quint32 size = static_cast<quint32>(entry.data.size());

        // Local file header signature
        writeLE32(fileData, 0x04034b50u);
        writeLE16(fileData, 20);        // version needed (2.0)
        writeLE16(fileData, 0);         // general purpose bit flag
        writeLE16(fileData, 0);         // compression method: STORE
        writeLE16(fileData, 0);         // last mod time
        writeLE16(fileData, 0);         // last mod date
        writeLE32(fileData, entry.crc32);
        writeLE32(fileData, size);      // compressed size
        writeLE32(fileData, size);      // uncompressed size
        writeLE16(fileData, static_cast<quint16>(nameBytes.size()));
        writeLE16(fileData, 0);         // extra field length
        fileData.append(nameBytes);
        fileData.append(entry.data);
    }

    quint32 centralDirOffset = static_cast<quint32>(fileData.size());

    // ── 写入中央目录 ──
    for (const auto& entry : zipEntries) {
        QByteArray nameBytes = entry.name.toUtf8();
        quint32 size = static_cast<quint32>(entry.data.size());

        writeLE32(fileData, 0x02014b50u);   // central directory signature
        writeLE16(fileData, 20);            // version made by
        writeLE16(fileData, 20);            // version needed
        writeLE16(fileData, 0);             // general purpose bit flag
        writeLE16(fileData, 0);             // compression method: STORE
        writeLE16(fileData, 0);             // last mod time
        writeLE16(fileData, 0);             // last mod date
        writeLE32(fileData, entry.crc32);
        writeLE32(fileData, size);          // compressed size
        writeLE32(fileData, size);          // uncompressed size
        writeLE16(fileData, static_cast<quint16>(nameBytes.size()));
        writeLE16(fileData, 0);             // extra field length
        writeLE16(fileData, 0);             // file comment length
        writeLE16(fileData, 0);             // disk number start
        writeLE16(fileData, 0);             // internal file attributes
        writeLE32(fileData, 0);             // external file attributes
        writeLE32(fileData, entry.offset);
        fileData.append(nameBytes);
    }

    quint32 centralDirSize = static_cast<quint32>(fileData.size()) - centralDirOffset;

    // ── End of Central Directory ──
    writeLE32(fileData, 0x06054b50u);
    writeLE16(fileData, 0);             // disk number
    writeLE16(fileData, 0);             // start disk
    writeLE16(fileData, static_cast<quint16>(zipEntries.size()));
    writeLE16(fileData, static_cast<quint16>(zipEntries.size()));
    writeLE32(fileData, centralDirSize);
    writeLE32(fileData, centralDirOffset);
    writeLE16(fileData, 0);             // comment length

    f.write(fileData);
    f.close();
    return true;
}

// ─────────────────────────────────────────────────────────────────────────────
// XML helper：转义特殊字符
// ─────────────────────────────────────────────────────────────────────────────
QString DocxWriter::xmlEscape(const QString& s)
{
    QString r = s;
    r.replace("&",  "&amp;");
    r.replace("<",  "&lt;");
    r.replace(">",  "&gt;");
    r.replace("\"", "&quot;");
    r.replace("'",  "&apos;");
    return r;
}

// ─────────────────────────────────────────────────────────────────────────────
// 生成一个段落（支持换行）
// ─────────────────────────────────────────────────────────────────────────────
QString DocxWriter::wrapParagraph(const QString& text, bool bold, int fontSize,
                                   const QString& align)
{
    QStringList lines = text.split('\n');
    QString xml;
    for (const QString& line : lines) {
        xml += "<w:p>";
        if (align != "left") {
            xml += "<w:pPr><w:jc w:val=\"" + align + "\"/></w:pPr>";
        }
        xml += "<w:r>";
        xml += "<w:rPr>";
        if (bold) xml += "<w:b/>";
        xml += QString("<w:sz w:val=\"%1\"/>").arg(fontSize);
        xml += "</w:rPr>";
        xml += "<w:t xml:space=\"preserve\">" + xmlEscape(line) + "</w:t>";
        xml += "</w:r></w:p>\n";
    }
    return xml;
}

// ─────────────────────────────────────────────────────────────────────────────
// 生成图片引用段落
// ─────────────────────────────────────────────────────────────────────────────
QString DocxWriter::wrapImage(int imageIdx, int widthEmu, int heightEmu)
{
    // rId 从 rId2 起（rId1 是 styles）
    QString rId = QString("rId%1").arg(imageIdx + 2);
    QString imgId = QString::number(imageIdx + 1);

    return QString(
        "<w:p><w:r><w:rPr/>"
        "<w:drawing>"
        "<wp:inline xmlns:wp=\"http://schemas.openxmlformats.org/drawingml/2006/wordprocessingDrawing\">"
        "<wp:extent cx=\"%1\" cy=\"%2\"/>"
        "<wp:docPr id=\"%3\" name=\"图片%3\"/>"
        "<a:graphic xmlns:a=\"http://schemas.openxmlformats.org/drawingml/2006/main\">"
        "<a:graphicData uri=\"http://schemas.openxmlformats.org/drawingml/2006/picture\">"
        "<pic:pic xmlns:pic=\"http://schemas.openxmlformats.org/drawingml/2006/picture\">"
        "<pic:nvPicPr>"
        "<pic:cNvPr id=\"%3\" name=\"图片%3\"/>"
        "<pic:cNvPicPr/>"
        "</pic:nvPicPr>"
        "<pic:blipFill>"
        "<a:blip r:embed=\"%4\" xmlns:r=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\"/>"
        "<a:stretch><a:fillRect/></a:stretch>"
        "</pic:blipFill>"
        "<pic:spPr>"
        "<a:xfrm><a:off x=\"0\" y=\"0\"/><a:ext cx=\"%1\" cy=\"%2\"/></a:xfrm>"
        "<a:prstGeom prst=\"rect\"><a:avLst/></a:prstGeom>"
        "</pic:spPr>"
        "</pic:pic>"
        "</a:graphicData>"
        "</a:graphic>"
        "</wp:inline>"
        "</w:drawing>"
        "</w:r></w:p>\n"
    ).arg(widthEmu).arg(heightEmu).arg(imgId).arg(rId);
}

// ─────────────────────────────────────────────────────────────────────────────
// [Content_Types].xml
// ─────────────────────────────────────────────────────────────────────────────
QByteArray DocxWriter::buildContentTypes(int imageCount)
{
    QString xml =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        "<Types xmlns=\"http://schemas.openxmlformats.org/package/2006/content-types\">"
        "<Default Extension=\"rels\" ContentType=\"application/vnd.openxmlformats-package.relationships+xml\"/>"
        "<Default Extension=\"xml\"  ContentType=\"application/xml\"/>"
        "<Default Extension=\"png\"  ContentType=\"image/png\"/>"
        "<Default Extension=\"jpeg\" ContentType=\"image/jpeg\"/>"
        "<Override PartName=\"/word/document.xml\""
        " ContentType=\"application/vnd.openxmlformats-officedocument.wordprocessingml.document.main+xml\"/>"
        "<Override PartName=\"/word/styles.xml\""
        " ContentType=\"application/vnd.openxmlformats-officedocument.wordprocessingml.styles+xml\"/>"
        "<Override PartName=\"/word/settings.xml\""
        " ContentType=\"application/vnd.openxmlformats-officedocument.wordprocessingml.settings+xml\"/>";

    for (int i = 0; i < imageCount; ++i) {
        xml += QString("<Override PartName=\"/word/media/image%1.png\""
                       " ContentType=\"image/png\"/>").arg(i + 1);
    }

    xml += "</Types>";
    return xml.toUtf8();
}

// ─────────────────────────────────────────────────────────────────────────────
// _rels/.rels
// ─────────────────────────────────────────────────────────────────────────────
QByteArray DocxWriter::buildRels()
{
    return
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">"
        "<Relationship Id=\"rId1\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument\""
        " Target=\"word/document.xml\"/>"
        "</Relationships>";
}

// ─────────────────────────────────────────────────────────────────────────────
// word/_rels/document.xml.rels
// ─────────────────────────────────────────────────────────────────────────────
QByteArray DocxWriter::buildDocumentRels(int imageCount)
{
    QString xml =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">"
        "<Relationship Id=\"rId1\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/styles\""
        " Target=\"styles.xml\"/>";

    for (int i = 0; i < imageCount; ++i) {
        xml += QString(
            "<Relationship Id=\"rId%1\""
            " Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/image\""
            " Target=\"media/image%2.png\"/>"
        ).arg(i + 2).arg(i + 1);
    }

    xml += "</Relationships>";
    return xml.toUtf8();
}

// ─────────────────────────────────────────────────────────────────────────────
// word/settings.xml
// ─────────────────────────────────────────────────────────────────────────────
QByteArray DocxWriter::buildSettings()
{
    return
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        "<w:settings xmlns:w=\"http://schemas.openxmlformats.org/wordprocessingml/2006/main\">"
        "<w:defaultTabStop w:val=\"720\"/>"
        "</w:settings>";
}

// ─────────────────────────────────────────────────────────────────────────────
// word/styles.xml（最小化样式）
// ─────────────────────────────────────────────────────────────────────────────
QByteArray DocxWriter::buildStyles()
{
    return
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        "<w:styles xmlns:w=\"http://schemas.openxmlformats.org/wordprocessingml/2006/main\""
        " xmlns:r=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\">"
        "<w:docDefaults><w:rPrDefault><w:rPr>"
        "<w:rFonts w:ascii=\"宋体\" w:hAnsi=\"宋体\" w:eastAsia=\"宋体\"/>"
        "<w:sz w:val=\"24\"/>"
        "</w:rPr></w:rPrDefault></w:docDefaults>"
        "<w:style w:type=\"paragraph\" w:styleId=\"Normal\" w:default=\"1\">"
        "<w:name w:val=\"Normal\"/>"
        "<w:pPr><w:spacing w:before=\"0\" w:after=\"120\"/></w:pPr>"
        "</w:style>"
        "</w:styles>";
}

// ─────────────────────────────────────────────────────────────────────────────
// word/document.xml
// ─────────────────────────────────────────────────────────────────────────────
QByteArray DocxWriter::buildDocument(const HeaderInfo& header,
                                      const QList<Section>& sections,
                                      int imageCount)
{
    Q_UNUSED(imageCount)

    QString body;

    // ── 标题 ──
    body += wrapParagraph("热分布计划", true, 36, "center");
    body += "<w:p/>\n";

    // ── 头部信息表格 ──
    auto makeTableRow = [](const QString& label, const QString& value) -> QString {
        return QString(
            "<w:tr>"
            "<w:tc><w:tcPr><w:tcW w:w=\"2000\" w:type=\"dxa\"/></w:tcPr>"
            "<w:p><w:r><w:rPr><w:b/></w:rPr><w:t>%1</w:t></w:r></w:p></w:tc>"
            "<w:tc><w:tcPr><w:tcW w:w=\"6000\" w:type=\"dxa\"/></w:tcPr>"
            "<w:p><w:r><w:t xml:space=\"preserve\">%2</w:t></w:r></w:p></w:tc>"
            "</w:tr>\n"
        ).arg(xmlEscape(label)).arg(xmlEscape(value));
    };

    body +=
        "<w:tbl>"
        "<w:tblPr><w:tblW w:w=\"8000\" w:type=\"dxa\"/>"
        "<w:tblBorders>"
        "<w:top    w:val=\"single\" w:sz=\"4\"/>"
        "<w:bottom w:val=\"single\" w:sz=\"4\"/>"
        "<w:left   w:val=\"single\" w:sz=\"4\"/>"
        "<w:right  w:val=\"single\" w:sz=\"4\"/>"
        "<w:insideH w:val=\"single\" w:sz=\"4\"/>"
        "<w:insideV w:val=\"single\" w:sz=\"4\"/>"
        "</w:tblBorders></w:tblPr>"
        "<w:tblGrid><w:gridCol w:w=\"2000\"/><w:gridCol w:w=\"6000\"/></w:tblGrid>";

    body += makeTableRow("文件名", header.fileName);
    body += makeTableRow("批  准", header.approver);
    body += makeTableRow("审  核", header.reviewer);
    body += makeTableRow("校  对", header.checker);
    body += makeTableRow("编  制", header.author);
    body += "</w:tbl>\n<w:p/>\n";

    // ── 正文各板块 ──
    int imgCounter = 0;
    for (const Section& sec : sections) {
        // 板块标题
        body += wrapParagraph(sec.title, true, 28, "left");

        // 板块内容文字
        if (!sec.content.isEmpty()) {
            body += wrapParagraph(sec.content, false, 24, "left");
        }

        // 图片（如果有）
        if (sec.hasImage && !sec.image.isNull()) {
            // 按比例计算 EMU（英制度量单位；1 inch = 914400 EMU，目标宽 14cm ≈ 5039370 EMU）
            const int targetWidthEmu = 5039370;
            double aspect = sec.image.height() > 0
                ? static_cast<double>(sec.image.height()) / sec.image.width() : 0.75;
            int targetHeightEmu = static_cast<int>(targetWidthEmu * aspect);
            body += wrapImage(imgCounter++, targetWidthEmu, targetHeightEmu);
        }

        body += "<w:p/>\n";
    }

    QString xml =
        "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
        "<w:document"
        " xmlns:wpc=\"http://schemas.microsoft.com/office/word/2010/wordprocessingCanvas\""
        " xmlns:w=\"http://schemas.openxmlformats.org/wordprocessingml/2006/main\""
        " xmlns:r=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\""
        " xmlns:wp=\"http://schemas.openxmlformats.org/drawingml/2006/wordprocessingDrawing\""
        " xmlns:a=\"http://schemas.openxmlformats.org/drawingml/2006/main\""
        " xmlns:pic=\"http://schemas.openxmlformats.org/drawingml/2006/picture\">"
        "<w:body>"
        + body +
        "<w:sectPr>"
        "<w:pgSz w:w=\"11906\" w:h=\"16838\"/>"
        "<w:pgMar w:top=\"1440\" w:right=\"1440\" w:bottom=\"1440\" w:left=\"1800\"/>"
        "</w:sectPr>"
        "</w:body></w:document>";

    return xml.toUtf8();
}

// ─────────────────────────────────────────────────────────────────────────────
// 主入口：写出 .docx 文件
// ─────────────────────────────────────────────────────────────────────────────
bool DocxWriter::write(const QString& filePath,
                        const HeaderInfo& header,
                        const QList<Section>& sections)
{
    // 统计含图片的板块数
    int imageCount = 0;
    for (const auto& sec : sections)
        if (sec.hasImage && !sec.image.isNull()) ++imageCount;

    zipOpen(filePath);

    // 必需 XML 文件
    zipAddFile("[Content_Types].xml",           buildContentTypes(imageCount));
    zipAddFile("_rels/.rels",                   buildRels());
    zipAddFile("word/document.xml",             buildDocument(header, sections, imageCount));
    zipAddFile("word/_rels/document.xml.rels",  buildDocumentRels(imageCount));
    zipAddFile("word/styles.xml",               buildStyles());
    zipAddFile("word/settings.xml",             buildSettings());

    // 图片文件
    int imgIdx = 0;
    for (const auto& sec : sections) {
        if (!sec.hasImage || sec.image.isNull()) continue;
        QByteArray pngData;
        QBuffer buf(&pngData);
        buf.open(QIODevice::WriteOnly);
        sec.image.save(&buf, "PNG");
        buf.close();
        zipAddFile(QString("word/media/image%1.png").arg(imgIdx + 1), pngData);
        ++imgIdx;
    }

    return zipClose();
}
