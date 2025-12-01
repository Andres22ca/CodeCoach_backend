#ifndef CODECOACH_DTO_PROBLEMDETAIL_H
#define CODECOACH_DTO_PROBLEMDETAIL_H

#include <QString>
#include <QStringList>

namespace cc::dto {

    struct ProblemDetail {
        QString id;
        QString title;
        QString difficulty;
        QStringList tags;
        QString statementHtml;   // HTML del enunciado
        QStringList examples;    // ejemplos de entrada/salida
    };

} // namespace cc::dto

#endif // CODECOACH_DTO_PROBLEMDETAIL_H
