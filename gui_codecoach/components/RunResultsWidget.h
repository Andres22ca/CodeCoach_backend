#ifndef CODECOACH_RUNRESULTSWIDGET_H
#define CODECOACH_RUNRESULTSWIDGET_H

#include <QTextBrowser>
#include "../dto/RunResults.h"

class RunResultsWidget : public QTextBrowser {
    Q_OBJECT
public:
    explicit RunResultsWidget(QWidget* parent = nullptr);

public slots:
    void render(const cc::dto::RunResults& r);
};

#endif
