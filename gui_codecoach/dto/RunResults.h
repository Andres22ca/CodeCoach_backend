#ifndef CODECOACH_DTO_RUNRESULTS_H
#define CODECOACH_DTO_RUNRESULTS_H

#include <QString>
#include <QVector>

namespace cc::dto {

    struct SingleTestResult {
        QString input;
        QString expected;
        QString output;
        bool passed = false;
        bool timeout = false;
        int exitCode = 0;
        int execTimeMs = 0;
    };

    struct RunResults {
        QString status;
        QString message;
        int totalTests = 0;
        int passed = 0;
        int failed = 0;
        int totalTimeMs = 0;
        QString compileError;
        QVector<SingleTestResult> tests;
    };

} // namespace cc::dto

#endif
