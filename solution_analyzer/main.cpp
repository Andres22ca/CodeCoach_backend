#include <iostream>
#include <string>

#include "httplib.h"
#include "json.hpp"

#include "ProblemRepository.h"
#include "Runner.h"
#include "Analyzer.h"

using json = nlohmann::json;

// Instancia global de mongocxx
mongocxx::instance globalMongoInstance{};

int main() {
    const std::string mongoUri  = "mongodb://localhost:27017";
    const std::string dbName    = "codecoach";
    const std::string collName  = "problems";

    ProblemRepository repo(mongoUri, dbName, collName);
    Analyzer analyzer;

    httplib::Server svr;

    svr.Get("/health", [](const httplib::Request&, httplib::Response& res) {
        json j;
        j["status"]  = "ok";
        j["service"] = "solution_analyzer";
        res.set_content(j.dump(2), "application/json");
    });

    svr.Post("/analyze", [&repo, &analyzer](const httplib::Request& req, httplib::Response& res) {
        try {
            auto j = json::parse(req.body);

            std::string problemId = j.value("problemId", "");
            std::string code      = j.value("code", "");

            if (problemId.empty() || code.empty() || !j.contains("runResult")) {
                res.status = 400;
                res.set_content(R"({"error":"problemId, code y runResult son requeridos"})", "application/json");
                return;
            }

            auto maybeProblem = repo.findById(problemId);
            if (!maybeProblem) {
                AnalyzeResponse r;
                r.feedback = "No se encontro el problema en la base de datos.";
                r.hints = { "Verifica que el problemId enviado exista en el gestor de problemas." };

                json out;
                out["feedback"] = r.feedback;
                out["hints"]    = r.hints;
                res.set_content(out.dump(2), "application/json");
                return;
            }

            Problem problem = *maybeProblem;

            // Reconstruir RunResult
            json jr = j["runResult"];
            RunResult rr;
            rr.status       = jr.value("status", "");
            rr.compileError = jr.value("compileError", "");
            rr.message      = jr.value("message", "");
            rr.totalTests   = jr.value("totalTests", 0);
            rr.passed       = jr.value("passed", 0);
            rr.failed       = jr.value("failed", 0);
            rr.totalTimeMs  = jr.value("totalTimeMs", 0);

            if (jr.contains("tests") && jr["tests"].is_array()) {
                for (auto& tj : jr["tests"]) {
                    SingleTestResult tr;
                    tr.input      = tj.value("input", "");
                    tr.expected   = tj.value("expected", "");
                    tr.output     = tj.value("output", "");
                    tr.passed     = tj.value("passed", false);
                    tr.timeout    = tj.value("timeout", false);
                    tr.exitCode   = tj.value("exitCode", 0);
                    tr.execTimeMs = tj.value("execTimeMs", 0);
                    rr.tests.push_back(std::move(tr));
                }
            }

            AnalyzeResponse ar = analyzer.analyze(problem, code, rr);

            json out;
            out["feedback"] = ar.feedback;
            out["hints"]    = ar.hints;
            res.set_content(out.dump(2), "application/json");
        }
        catch (const std::exception& ex) {
            res.status = 500;
            json err;
            err["error"] = ex.what();
            res.set_content(err.dump(2), "application/json");
        }
    });

    std::cout << "Solution Analyzer escuchando en http://localhost:8082\n";
    svr.listen("0.0.0.0", 8082);

    return 0;
}
