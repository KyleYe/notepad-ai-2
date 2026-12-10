#include "editorwindow.h"
#include <QAction>
#include <QFileDialog>
#include <QMessageBox>
#include <QMenuBar>
#include <QPlainTextEdit>
#include <QTimer>
#include <QLineEdit>
#include <QFileInfo>
#include <QTextBlock>
#include <QSaveFile>
#include <qt_windows.h>

class FaultInjectingSaveFile : public QSaveFile
{
public:
    using QSaveFile::QSaveFile;
    static inline bool failWrite = false;

protected:
    qint64 writeData(const char *data, qint64 size) override
    {
        if (failWrite) {
            QSaveFile::writeData(data, size / 2);
            setErrorString("Injected short write");
            return size / 2;
        }
        return QSaveFile::writeData(data, size);
    }
};

#define QSaveFile FaultInjectingSaveFile
#include "../src/document.cpp"
#undef QSaveFile
#include "document.h"
#include <QApplication>
#include <QFile>
#include <QTemporaryDir>

void check(bool condition, const char *description)
{
    if (!condition)
        { fprintf(stderr, "%s\n", description); std::exit(1); }
}

void writeBytes(const QString &path, const QByteArray &bytes)
{
    QFile file(path);
    check(file.open(QIODevice::WriteOnly), "create fixture");
    check(file.write(bytes) == bytes.size(), "write fixture");
}

int main(int argc, char **argv)
{
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication app(argc, argv);
    QTimer::singleShot(15000, &app, [] { fprintf(stderr, "dialog timed out: %s\n", QApplication::activeModalWidget() ? qPrintable(QApplication::activeModalWidget()->windowTitle()) : "no active modal"); std::exit(2); });
    QTemporaryDir dir;
    check(dir.isValid(), "temporary directory");
    const QString path = dir.filePath("sample.txt");
    const QByteArray bom = QByteArray::fromHex("efbbbf");
    const QString chinese = QStringLiteral("\u7532\u4e59\u4e19");
    QString error;
    const auto read = [&](const QByteArray &bytes) {
        writeBytes(path, bytes);
        return readDocument(path, error);
    };
    auto doc = read(chinese.toUtf8());
    check(doc && doc->text == chinese && !doc->hasBom && doc->path == path, "Chinese");
    doc = read({});
    check(doc && doc->text.isEmpty() && !doc->hasBom, "empty");
    doc = read(bom);
    check(doc && doc->text.isEmpty() && doc->hasBom, "BOM only");
    doc = read(bom + bom);
    check(doc && doc->text == QString(QChar(0xfeff)), "second BOM is content");
    for (const auto hex : {"ff", "e4b8", "c080", "eda080", "f4908080"}) {
        check(!read(QByteArray::fromHex(hex)) && error.contains("UTF-8"), hex);
    }
    const QByteArray first = QStringLiteral("\u7532").toUtf8();
    const QByteArray second = QStringLiteral("\u4e59").toUtf8();
    const QByteArray third = QStringLiteral("\u4e19").toUtf8();
    const QString replacement = QStringLiteral("\u5df2\u4fee\u6539");
    for (const QByteArray prefix : {QByteArray(), bom}) {
        for (const QByteArray eol : {QByteArray("\n"), QByteArray("\r\n")}) {
            for (int endings = 0; endings < 3; ++endings) {
                const QByteArray tail = eol.repeated(endings);
                doc = read(prefix + first + eol + second + eol + third + tail);
                check(bool(doc), "read format fixture");
                QString edited = doc->text;
                edited.replace(QChar(0x4e59), replacement);
                check(encodeDocument(*doc, edited) ==
                          prefix + first + eol + replacement.toUtf8() + eol + third + tail,
                      "format bytes");
            }
        }
    }
    const auto diskBytes = [&] {
        QFile file(path);
        check(file.open(QIODevice::ReadOnly), "read disk bytes");
        return file.readAll();
    };
    doc = read("original");
    check(bool(doc), "read save fixture");
    const QString edited = QStringLiteral("replacement");
    FaultInjectingSaveFile::failWrite = true;
    check(!saveDocument(*doc, edited, error) && error == "Injected short write", "write failed");
    check(diskBytes() == "original", "write failure preserved original");
    FaultInjectingSaveFile::failWrite = false;

    const HANDLE lock = CreateFileW(reinterpret_cast<LPCWSTR>(path.utf16()), GENERIC_READ,
                                   FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    check(lock != INVALID_HANDLE_VALUE, "lock original against replacement");
    check(!saveDocument(*doc, edited, error), "commit failed");
    check(diskBytes() == "original", "commit failure preserved original");
    CloseHandle(lock);
    check(saveDocument(*doc, edited, error), "save succeeds after unlock");
    check(diskBytes() == edited.toUtf8(), "successful save bytes");
    const QString goodPath = dir.filePath("good.txt");
    const QString badPath = dir.filePath("bad.txt");
    writeBytes(goodPath, "one\ntwo");
    writeBytes(badPath, QByteArray::fromHex("ff"));

    EditorWindow window;
    window.show();
    auto *editor = window.findChild<QPlainTextEdit *>();
    check(editor && editor->isVisible(), "multiline editor visible");
    const auto openPath = [&](const QString &requested, const QString &expectedError = {}) {
        fprintf(stderr, "Opening %s\n", qPrintable(requested));
        bool errorShown = false;
        QTimer::singleShot(100, &window, [&] {
            auto *dialog = qobject_cast<QFileDialog *>(QApplication::activeModalWidget());
            check(dialog, "open dialog");
            dialog->setDirectory(QFileInfo(requested).absolutePath());
            dialog->findChild<QLineEdit *>("fileNameEdit")->setText(QFileInfo(requested).fileName());
            fprintf(stderr, "Selected %s\n", qPrintable(dialog->selectedFiles().join("|")));
            QMetaObject::invokeMethod(dialog, "accept");
            if (!expectedError.isEmpty()) {
                QTimer::singleShot(100, &window, [&] {
                    auto *message = qobject_cast<QMessageBox *>(QApplication::activeModalWidget());
                    check(message && message->text().contains(expectedError), "open error message");
                    errorShown = true;
                    message->accept();
                });
            }
        });
        window.menuBar()->actions().first()->menu()->actions().first()->trigger();
        check(errorShown == !expectedError.isEmpty(), "open result");
    };
    openPath(goodPath);
    check(window.windowFilePath() == goodPath && editor->toPlainText() == "one\ntwo",
          "good file installed");
    editor->insertPlainText("edited ");
    const QString pending = editor->toPlainText();
    check(window.isWindowModified(), "editing marks dirty");
    openPath(badPath, "UTF-8");
    check(window.windowFilePath() == goodPath && editor->toPlainText() == pending
              && window.isWindowModified(), "invalid open preserves the current document");
    auto *save = window.menuBar()->actions().first()->menu()->actions().at(1);
    check(save->isEnabled(), "save action enabled");
    const HANDLE uiLock = CreateFileW(reinterpret_cast<LPCWSTR>(goodPath.utf16()), GENERIC_READ,
                                     FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    check(uiLock != INVALID_HANDLE_VALUE, "lock current document");
    bool saveErrorShown = false;
    QTimer::singleShot(100, &window, [&] {
        auto *message = qobject_cast<QMessageBox *>(QApplication::activeModalWidget());
        check(message && message->windowTitle() == "Save Failed", "save error message");
        saveErrorShown = true;
        message->accept();
    });
    save->trigger();
    const auto bytesAt = [](const QString &filePath) {
        QFile file(filePath);
        check(file.open(QIODevice::ReadOnly), "read disk bytes");
        return file.readAll();
    };
    check(saveErrorShown && editor->toPlainText() == pending && window.isWindowModified()
              && save->isEnabled() && bytesAt(goodPath) == "one\ntwo", "failed save state");
    CloseHandle(uiLock);
    save->trigger();
    check(!window.isWindowModified() && !save->isEnabled() && bytesAt(goodPath) == pending.toUtf8(),
          "successful retry state");
    auto *close = window.menuBar()->actions().first()->menu()->actions().at(2);
    const auto replaceSecondLine = [&] {
        auto cursor = editor->textCursor();
        cursor.movePosition(QTextCursor::Start);
        cursor.movePosition(QTextCursor::NextBlock);
        cursor.movePosition(QTextCursor::EndOfBlock, QTextCursor::KeepAnchor);
        check(cursor.selectedText() == QString::fromUtf8(second), "select second line");
        cursor.insertText(replacement);
    };
    for (const QByteArray prefix : {QByteArray(), bom}) {
        for (const QByteArray eol : {QByteArray("\n"), QByteArray("\r\n")}) {
            for (bool finalNewline : {false, true}) {
                const QByteArray tail = finalNewline ? eol : QByteArray();
                close->trigger();
                check(window.windowFilePath().isEmpty() && !editor->isEnabled(), "closed file");
                writeBytes(path, prefix + first + eol + second + eol + third + tail);
                openPath(path);
                check(editor->toPlainText() == QString::fromUtf8(first + "\n" + second + "\n" + third
                                            + (finalNewline ? "\n" : "")), "original displayed lines");
                replaceSecondLine();
                save->trigger();
                check(bytesAt(path) == prefix + first + eol + replacement.toUtf8() + eol + third + tail,
                      "window saved exact bytes");
                close->trigger();
                openPath(path);
                check(editor->toPlainText() == QString::fromUtf8(first + "\n" + replacement.toUtf8()
                                                + "\n" + third + (finalNewline ? "\n" : "")),
                      "reopened displayed lines");
            }
        }
    }
    close->trigger();
    const QString special = QStringLiteral("A\t\u00a0\u2009\u202f\u3000\u2028Z");
    const QByteArray richLine = special.toUtf8();
    const QByteArray blanks("\r\n\r\n\r\n");
    writeBytes(path, bom + richLine + "\r\n" + second + "\r\n" + third + blanks);
    openPath(path);
    check(editor->document()->begin().text() == special, "special inline whitespace loaded");
    replaceSecondLine();
    save->trigger();
    check(bytesAt(path) == bom + richLine + "\r\n" + replacement.toUtf8() + "\r\n" + third + blanks,
          "inline whitespace and consecutive trailing lines preserved");
    close->trigger();
    openPath(path);
    check(editor->document()->begin().text() == special && editor->document()->blockCount() == 6,
          "special inline whitespace and trailing empty blocks reopened");
}
