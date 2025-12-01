#ifndef CODECOACH_DTO_PROBLEMSUMMARY_H
#define CODECOACH_DTO_PROBLEMSUMMARY_H

#include <QString>
#include <QStringList>

namespace cc::dto {

    struct ProblemSummary {
        QString id;
        QString title;
        QString difficulty;
        QStringList tags;
    };
//..
} // namespace cc::dto

#endif
