#include <iostream>
#include <string>
#include <random>

#include "httplib.h"
#include "json.hpp"

#include "Problem.h"
#include "ProblemRepository.h"

using json = nlohmann::json;

// Instancia mongo
mongocxx::instance globalMongoInstance{};

int main() {
    // Config
    const std::string mongoUri  = "mongodb://localhost:27017";
    const std::string dbName    = "codecoach";
    const std::string collName  = "problems";

    ProblemRepository repo(mongoUri, dbName, collName);

    httplib::Server svr;

    // ----------- GET /health -----------
    svr.Get("/health", [](const httplib::Request&, httplib::Response& res) {
        json j;
        j["status"]  = "ok";
        j["service"] = "problem_manager";
        res.set_content(j.dump(2), "application/json");
    });

    // ----------- POST /problems -----------
    svr.Post("/problems", [&repo](const httplib::Request& req, httplib::Response& res) {
        try {
            auto j = json::parse(req.body);

            Problem p;
            p.title      = j.value("title", "");
            p.statement  = j.value("statement", "");
            p.difficulty = j.value("difficulty", "Easy");

            if (j.contains("tags") && j["tags"].is_array()) {
                for (auto& t : j["tags"]) p.tags.push_back(t.get<std::string>());
            }

            if (j.contains("categories") && j["categories"].is_array()) {
                for (auto& c : j["categories"]) p.categories.push_back(c.get<std::string>());
            }

            if (j.contains("tests") && j["tests"].is_array()) {
                for (auto& tj : j["tests"]) {
                    TestCase tc;
                    tc.input          = tj.value("input", "");
                    tc.expectedOutput = tj.value("expectedOutput", "");
                    p.tests.push_back(std::move(tc));
                }
            }

            // Validación mínima
            if (p.title.empty() || p.statement.empty()) {
                res.status = 400;
                res.set_content(R"({"error":"title and statement are required"})", "application/json");
                return;
            }

            Problem stored = repo.insert(p);

            json out;
            out["id"]         = stored.id;
            out["title"]      = stored.title;
            out["difficulty"] = stored.difficulty;

            res.status = 201;
            res.set_content(out.dump(2), "application/json");
        }
        catch (const std::exception& ex) {
            res.status = 500;
            json err;
            err["error"] = ex.what();
            res.set_content(err.dump(2), "application/json");
        }
    });

    // ----------- GET /problems -----------
    svr.Get("/problems", [&repo](const httplib::Request& req, httplib::Response& res) {
        int limit = 50;
        auto limitStr = req.get_param_value("limit");
        if (!limitStr.empty()) {
            try {
                limit = std::stoi(limitStr);
            } catch (...) {}
        }

        auto problems = repo.findAll(limit);
        json arr = json::array();

        for (const auto& p : problems) {
            json j;
            j["id"]         = p.id;
            j["title"]      = p.title;
            j["difficulty"] = p.difficulty;
            j["tags"]       = p.tags;
            j["categories"] = p.categories;
            arr.push_back(j);
        }

        res.set_content(arr.dump(2), "application/json");
    });

    // ----------- GET /problems/{id} -----------
    // Ej: /problems/692d3845864bbf0678069101
    svr.Get(R"(/problems/([0-9a-fA-F]+))", [&repo](const httplib::Request& req, httplib::Response& res) {
        std::string id = req.matches[1];

        auto maybe = repo.findById(id);
        if (!maybe) {
            res.status = 404;
            res.set_content(R"({"error":"problem not found"})", "application/json");
            return;
        }

        const auto& p = *maybe;
        json j;
        j["id"]         = p.id;
        j["title"]      = p.title;
        j["statement"]  = p.statement;
        j["difficulty"] = p.difficulty;
        j["tags"]       = p.tags;
        j["categories"] = p.categories;

        // tests (incluimos input/expectedOutput para el motor de evaluación)
        json tests = json::array();
        for (const auto& t : p.tests) {
            json tj;
            tj["input"]          = t.input;
            tj["expectedOutput"] = t.expectedOutput;
            tests.push_back(tj);
        }
        j["tests"] = tests;

        res.set_content(j.dump(2), "application/json");
    });

    // ----------- GET /problems/random?category=XXXX -----------
    svr.Get("/problems/random", [&repo](const httplib::Request& req, httplib::Response& res) {
        auto cat = req.get_param_value("category");
        if (cat.empty()) {
            res.status = 400;
            res.set_content(R"({"error":"category query param required"})", "application/json");
            return;
        }

        auto maybe = repo.randomByCategory(cat);
        if (!maybe) {
            res.status = 404;
            res.set_content(R"({"error":"no problems for that category"})", "application/json");
            return;
        }

        const auto& p = *maybe;
        json j;
        j["id"]         = p.id;
        j["title"]      = p.title;
        j["statement"]  = p.statement;
        j["difficulty"] = p.difficulty;
        j["tags"]       = p.tags;
        j["categories"] = p.categories;

        res.set_content(j.dump(2), "application/json");
    });

    std::cout << "Problem Manager escuchando en http://localhost:8080\n";
    svr.listen("0.0.0.0", 8080);

    return 0;
}
