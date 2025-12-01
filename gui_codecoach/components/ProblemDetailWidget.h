#ifndef CODECOACH_PROBLEMDETAILWIDGET_H
#define CODECOACH_PROBLEMDETAILWIDGET_H

#include <QTextBrowser>
#include "../dto/ProblemDetail.h"

class ProblemDetailWidget : public QTextBrowser {
    Q_OBJECT
public:
    explicit ProblemDetailWidget(QWidget* parent = nullptr);

public slots:
    void render(const cc::dto::ProblemDetail& d);
};

#endif // CODECOACH_PROBLEMDETAILWIDGET_H
