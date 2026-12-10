#include "editorwindow.h"

#include <QCloseEvent>
#include <QFileDialog>
#include <QKeySequence>
#include <QMenuBar>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QTextBlock>

EditorWindow::EditorWindow()
    : editor_(new QPlainTextEdit(this))
{
    editor_->setEnabled(false);
    setCentralWidget(editor_);
    resize(800, 600);
    updateTitle();

    auto *fileMenu = menuBar()->addMenu(tr("&File"));
    fileMenu->addAction(tr("&Open..."), QKeySequence::Open, this, &EditorWindow::open);
    saveAction_ = fileMenu->addAction(tr("&Save"), QKeySequence::Save, this, &EditorWindow::save);
    closeAction_ = fileMenu->addAction(tr("&Close"), QKeySequence::Close,
                                     this, &EditorWindow::closeDocument);
    saveAction_->setEnabled(false);
    closeAction_->setEnabled(false);
    connect(editor_->document(), &QTextDocument::modificationChanged,
            this, &EditorWindow::updateModified);
}

void EditorWindow::open()
{
    const QString path = QFileDialog::getOpenFileName(this, tr("Open UTF-8 Text File"));
    if (path.isEmpty())
        return;

    QString error;
    auto candidate = readDocument(path, error);
    if (!candidate) {
        QMessageBox::critical(this, tr("Open Failed"), error);
        return;
    }

    if (!confirmDiscard())
        return;

    editor_->setPlainText(candidate->text);
    document_ = std::move(candidate);
    editor_->document()->setModified(false);
    updateModified(false);
    updateTitle();
    editor_->setEnabled(true);
    closeAction_->setEnabled(true);
    editor_->setFocus();
}

void EditorWindow::save()
{
    if (!document_)
        return;

    const QString text = editorText();
    QString error;
    if (!saveDocument(*document_, text, error)) {
        QMessageBox::critical(this, tr("Save Failed"), error);
        return;
    }

    document_->text = text;
    editor_->document()->setModified(false);
}

QString EditorWindow::editorText() const
{
    const QTextDocument *contents = editor_->document();
    QString text;
    text.reserve(contents->characterCount() - 1);
    const auto first = contents->begin();
    for (auto block = first; block.isValid(); block = block.next()) {
        if (block != first)
            text += u'\n';
        text += block.text();
    }
    return text;
}

bool EditorWindow::confirmDiscard()
{
    return !isWindowModified()
        || QMessageBox::question(this, tr("Unsaved Changes"), tr("Discard your unsaved changes?"),
                                 QMessageBox::Discard | QMessageBox::Cancel,
                                 QMessageBox::Cancel) == QMessageBox::Discard;
}

void EditorWindow::closeDocument()
{
    if (!confirmDiscard())
        return;

    document_.reset();
    editor_->clear();
    editor_->document()->setModified(false);
    updateModified(false);
    editor_->setEnabled(false);
    closeAction_->setEnabled(false);
    updateTitle();
}

void EditorWindow::closeEvent(QCloseEvent *event)
{
    event->setAccepted(confirmDiscard());
}

void EditorWindow::updateModified(bool modified)
{
    const bool modifiedDocument = document_.has_value() && modified;
    setWindowModified(modifiedDocument);
    saveAction_->setEnabled(modifiedDocument);
}

void EditorWindow::updateTitle()
{
    setWindowFilePath(document_ ? document_->path : QString());
    setWindowTitle(document_ ? tr("%1[*] - Local Text Editor").arg(document_->path)
                             : tr("Local Text Editor[*]"));
}
