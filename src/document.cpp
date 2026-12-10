#include "document.h"

#include <QCoreApplication>
#include <QFile>
#include <QSaveFile>
#include <QStringDecoder>

namespace {
constexpr char utf8Bom[] = "\xef\xbb\xbf";
}

std::optional<Document> readDocument(const QString &path, QString &error)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        error = file.errorString();
        return std::nullopt;
    }
    const QByteArray bytes = file.readAll();
    if (file.error() != QFileDevice::NoError) {
        error = file.errorString();
        return std::nullopt;
    }

    const bool hasBom = bytes.startsWith(utf8Bom);
    const QByteArrayView payload = QByteArrayView(bytes).sliced(hasBom ? 3 : 0);
    QStringDecoder decoder(QStringDecoder::Utf8, QStringDecoder::Flag::Stateless
                                                   | QStringDecoder::Flag::ConvertInitialBom);
    QString text = decoder(payload);
    if (decoder.hasError()) {
        error = QCoreApplication::translate("Document", "The file could not be read as UTF-8.");
        return std::nullopt;
    }
    const bool usesCrlf = text.contains(QStringLiteral("\r\n"));
    text.replace(QStringLiteral("\r\n"), QStringLiteral("\n"));
    return Document{path, text, hasBom, usesCrlf};
}

QByteArray encodeDocument(const Document &document, const QString &text)
{
    QString formatted = text;
    if (document.usesCrlf)
        formatted.replace(QStringLiteral("\n"), QStringLiteral("\r\n"));

    QByteArray bytes = formatted.toUtf8();
    if (document.hasBom)
        bytes.prepend(utf8Bom);
    return bytes;
}

bool saveDocument(const Document &document, const QString &text, QString &error)
{
    const QByteArray bytes = encodeDocument(document, text);
    QSaveFile file(document.path);
    file.setDirectWriteFallback(false);
    if (!file.open(QIODevice::WriteOnly)) {
        error = file.errorString();
        return false;
    }
    if (file.write(bytes) != bytes.size()) {
        error = file.errorString();
        file.cancelWriting();
        return false;
    }
    if (!file.commit()) {
        error = file.errorString();
        return false;
    }
    return true;
}
