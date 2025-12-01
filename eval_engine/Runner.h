#ifndef CODECOACH_EVAL_RUNNER_H
#define CODECOACH_EVAL_RUNNER_H

#include <string>
#include <vector>
#include <optional>

#include "ProblemRepository.h"

struct SingleTestResult {
    std::string input;
    std::string expected;
    std::string output;
    bool        passed = false;
    bool        timeout = false;
    int         exitCode = 0;
    long long   execTimeMs = 0;
};

struct RunResult {
    std::string status;           // "ok", "compile_error", "problem_not_found", "internal_error"
    std::string compileError;     // solo si status == "compile_error"
    std::string message;          // mensajes adicionales
    int         totalTests = 0;
    int         passed = 0;
    int         failed = 0;
    long long   totalTimeMs = 0;
    std::vector<SingleTestResult> tests;
};

class Runner {
public:
    explicit Runner(ProblemRepository& repo);

    RunResult run(const std::string& problemId, const std::string& sourceCode);

private:
    ProblemRepository& repo_;

    std::string createTempDir() const;
    bool writeFile(const std::string& path, const std::string& content) const;
    std::string readFile(const std::string& path) const;
    std::string trim(const std::string& s) const;
};

#endif // CODECOACH_EVAL_RUNNER_H
