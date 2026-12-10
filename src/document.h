#pragma once

#include <QByteArray>
#include <QString>
#include <optional>

struct Document
{
    QString path;
    QString text;
    bool hasBom;
    bool usesCrlf;
};

std::optional<Document> readDocument(const QString &path, QString &error);
QByteArray encodeDocument(const Document &document, const QString &text);
bool saveDocument(const Document &document, const QString &text, QString &error);
