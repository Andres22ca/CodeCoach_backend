#include <iostream>
#include <string>

#include "httplib.h"
#include "json.hpp"

#include "ProblemRepository.h"
#include "Runner.h"

using json = nlohmann::json;

// Instancia global de mongocxx para este servicio
mongocxx::instance globalMongoInstance{};

int main() {
    // Config igual que el problem_manager (misma base de datos)
    const std::string mongoUri  = "mongodb://localhost:27017";
    const std::string dbName    = "codecoach";
    const std::string collName  = "problems";

    ProblemRepository repo(mongoUri, dbName, collName);
    Runner runner(repo);

    httplib::Server svr;

    // ----------- GET /health -----------
    svr.Get("/health", [](const httplib::Request&, httplib::Response& res) {
        json j;
        j["status"]  = "ok";
        j["service"] = "eval_engine";
        res.set_content(j.dump(2), "application/json");
    });

    // ----------- POST /run -----------
    // Body JSON: { "problemId": "...", "code": "int main() { ... }" }
    svr.Post("/run", [&runner](const httplib::Request& req, httplib::Response& res) {
        try {
            auto j = json::parse(req.body);

            std::string problemId = j.value("problemId", "");
            std::string code      = j.value("code", "");

            if (problemId.empty() || code.empty()) {
                res.status = 400;
                res.set_content(R"({"error":"problemId and code are required"})", "application/json");
                return;
            }

            RunResult r = runner.run(problemId, code);

            json out;
            out["status"]       = r.status;
            out["message"]      = r.message;
            out["totalTests"]   = r.totalTests;
            out["passed"]       = r.passed;
            out["failed"]       = r.failed;
            out["totalTimeMs"]  = r.totalTimeMs;
            out["compileError"] = r.compileError;

            json testArr = json::array();
            for (const auto& tr : r.tests) {
                json tj;
                tj["input"]       = tr.input;
                tj["expected"]    = tr.expected;
                tj["output"]      = tr.output;
                tj["passed"]      = tr.passed;
                tj["timeout"]     = tr.timeout;
                tj["exitCode"]    = tr.exitCode;
                tj["execTimeMs"]  = tr.execTimeMs;
                testArr.push_back(tj);
            }
            out["tests"] = testArr;

            res.set_content(out.dump(2), "application/json");
        }
        catch (const std::exception& ex) {
            res.status = 500;
            json err;
            err["error"] = ex.what();
            res.set_content(err.dump(2), "application/json");
        }
    });

    std::cout << "Eval Engine escuchando en http://localhost:8081\n";
    svr.listen("0.0.0.0", 8081);

    return 0;
}
