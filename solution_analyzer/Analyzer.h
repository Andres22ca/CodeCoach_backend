#ifndef CODECOACH_ANALYZER_H
#define CODECOACH_ANALYZER_H

#include <string>
#include <vector>

#include "Problem.h"
#include "Runner.h"          // RunResult y SingleTestResult

struct AnalyzeResponse {
    std::string feedback;
    std::vector<std::string> hints;
};

class Analyzer {
public:
    Analyzer() = default;

    AnalyzeResponse analyze(const Problem& problem,
                            const std::string& code,
                            const RunResult& runResult);
};

#endif // CODECOACH_ANALYZER_H
