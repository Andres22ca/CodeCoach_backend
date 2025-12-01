#include "CodeEditorWidget.h"

CodeEditorWidget::CodeEditorWidget(QWidget* parent)
    : QPlainTextEdit(parent)
{
    setPlainText("// Escribe tu solucion en C++ aqui...\n");
    setTabStopDistance(4 * fontMetrics().horizontalAdvance(' '));
}

QString CodeEditorWidget::code() const {
    return toPlainText();
}

void CodeEditorWidget::setCode(const QString& c) {
    setPlainText(c);
}
