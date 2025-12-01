#ifndef CODECOACH_CODEEDITORWIDGET_H
#define CODECOACH_CODEEDITORWIDGET_H

#include <QPlainTextEdit>

class CodeEditorWidget : public QPlainTextEdit {
    Q_OBJECT
public:
    explicit CodeEditorWidget(QWidget* parent = nullptr);

    QString code() const;
public slots:
    void setCode(const QString& c);
};

#endif
