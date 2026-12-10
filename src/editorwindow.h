#pragma once

#include "document.h"

#include <QMainWindow>

class QPlainTextEdit;
class QAction;
class QCloseEvent;

class EditorWindow final : public QMainWindow
{
public:
    EditorWindow();

private:
    void closeEvent(QCloseEvent *event) override;
    void open();
    void save();
    void closeDocument();
    bool confirmDiscard();
    QString editorText() const;
    void updateModified(bool modified);
    void updateTitle();

    QPlainTextEdit *editor_;
    QAction *saveAction_;
    QAction *closeAction_;
    std::optional<Document> document_;
};
