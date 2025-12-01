#include "Runner.h"

#include <filesystem>
#include <fstream>
#include <chrono>
#include <cstdlib>
#include <sstream>

namespace fs = std::filesystem;

Runner::Runner(ProblemRepository& repo)
    : repo_(repo)
{
}

RunResult Runner::run(const std::string& problemId, const std::string& sourceCode) {
    RunResult result;

    // 1) Buscar el problema (y sus tests) en Mongo
    auto maybeProblem = repo_.findById(problemId);
    if (!maybeProblem) {
        result.status  = "problem_not_found";
        result.message = "No problem with that id";
        return result;
    }
    Problem problem = *maybeProblem;

    if (problem.tests.empty()) {
        result.status  = "ok";
        result.message = "Problem has no test cases";
        return result;
    }

    result.totalTests = static_cast<int>(problem.tests.size());

    // 2) Crear directorio temporal para este run
    std::string runDir = createTempDir();
    if (runDir.empty()) {
        result.status  = "internal_error";
        result.message = "Could not create temp directory";
        return result;
    }

    fs::path runPath(runDir);
    fs::create_directories(runPath);

    // 3) Guardar el código fuente
    fs::path srcPath        = runPath / "solution.cpp";
    fs::path exePath        = runPath / "solution.out";
    fs::path compileErrPath = runPath / "compile_errors.txt";

    if (!writeFile(srcPath.string(), sourceCode)) {
        result.status  = "internal_error";
        result.message = "Could not write source file";
        return result;
    }

    // 4) Compilar con g++
    std::ostringstream compileCmd;
    compileCmd << "cd " << runPath.string()
               << " && g++ -std=c++20 -O2 solution.cpp -o solution.out 2>compile_errors.txt";

    int compileCode = std::system(compileCmd.str().c_str());
    if (compileCode != 0) {
        result.status       = "compile_error";
        result.compileError = readFile(compileErrPath.string());
        result.message      = "Compilation failed";
        return result;
    }

    // 5) Ejecutar tests uno por uno
    auto startAll = std::chrono::high_resolution_clock::now();

    for (const auto& tc : problem.tests) {
        SingleTestResult tr;
        tr.input    = tc.input;
        tr.expected = tc.expectedOutput;

        // Escribir input en archivo
        fs::path inPath  = runPath / "input.txt";
        fs::path outPath = runPath / "output.txt";
        fs::path errPath = runPath / "runtime_err.txt";

        writeFile(inPath.string(), tc.input);

        // Comando: timeout 1s ./solution < input.txt > output.txt 2>runtime_err.txt
        std::ostringstream runCmd;
        runCmd << "cd " << runPath.string()
               << " && timeout 1s ./solution.out < input.txt > output.txt 2>runtime_err.txt";

        auto start = std::chrono::high_resolution_clock::now();
        int rc = std::system(runCmd.str().c_str());
        auto end = std::chrono::high_resolution_clock::now();

        long long ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        tr.execTimeMs = ms;

        // rc: 0 = OK, 124 = timeout (por comando timeout de GNU)
        if (WIFEXITED(rc)) {
            int ec = WEXITSTATUS(rc);
            tr.exitCode = ec;
            if (ec == 124) {
                tr.timeout = true;
            }
        } else {
            tr.exitCode = rc;
        }

        tr.output = readFile(outPath.string());

        std::string expectedTrim = trim(tr.expected);
        std::string outputTrim   = trim(tr.output);

        tr.passed = (!tr.timeout && expectedTrim == outputTrim);
        if (tr.passed) {
            result.passed++;
        } else {
            result.failed++;
        }

        result.tests.push_back(std::move(tr));
    }

    auto endAll = std::chrono::high_resolution_clock::now();
    result.totalTimeMs = std::chrono::duration_cast<std::chrono::milliseconds>(endAll - startAll).count();

    result.status = "ok";
    return result;
}

std::string Runner::createTempDir() const {
    try {
        fs::path base = fs::temp_directory_path() / "codecoach_runs";
        fs::create_directories(base);

        auto now = std::chrono::high_resolution_clock::now().time_since_epoch().count();
        std::ostringstream oss;
        oss << "run_" << now;
        fs::path runDir = base / oss.str();
        fs::create_directories(runDir);
        return runDir.string();
    } catch (...) {
        return {};
    }
}

bool Runner::writeFile(const std::string& path, const std::string& content) const {
    std::ofstream ofs(path, std::ios::binary);
    if (!ofs) return false;
    ofs << content;
    return true;
}

std::string Runner::readFile(const std::string& path) const {
    std::ifstream ifs(path, std::ios::binary);
    if (!ifs) return {};
    std::ostringstream oss;
    oss << ifs.rdbuf();
    return oss.str();
}

std::string Runner::trim(const std::string& s) const {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    if (start == s.size()) return "";

    size_t end = s.size() - 1;
    while (end > start && std::isspace(static_cast<unsigned char>(s[end]))) {
        --end;
    }

    return s.substr(start, end - start + 1);
}
