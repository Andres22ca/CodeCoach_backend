#ifndef CODECOACH_PROBLEMLISTWIDGET_H
#define CODECOACH_PROBLEMLISTWIDGET_H

#include <QListWidget>
#include "../dto/ProblemSummary.h"

class ProblemListWidget : public QListWidget {
    Q_OBJECT
public:
    explicit ProblemListWidget(QWidget* parent = nullptr);

public slots:
    void setProblems(const QVector<cc::dto::ProblemSummary>& list);

    signals:
        void problemSelected(const QString& id);

private slots:
    void onCurrentRowChanged(int row);
};

#endif
