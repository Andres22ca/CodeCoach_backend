#include "Analyzer.h"

#include <sstream>
#include <iostream>

#include "httplib.h"
#include "json.hpp"

using json = nlohmann::json;


AnalyzeResponse Analyzer::analyze(const Problem& problem,
                                  const std::string& code,
                                  const RunResult& runResult)
{
    AnalyzeResponse out;

    // 1) Construir JSON resumido del resultado de ejecución
    json runJson;
    runJson["status"]       = runResult.status;
    runJson["message"]      = runResult.message;
    runJson["totalTests"]   = runResult.totalTests;
    runJson["passed"]       = runResult.passed;
    runJson["failed"]       = runResult.failed;
    runJson["totalTimeMs"]  = runResult.totalTimeMs;
    runJson["compileError"] = runResult.compileError;

    json testsArr = json::array();
    for (const auto& t : runResult.tests) {
        json tj;
        tj["input"]      = t.input;
        tj["expected"]   = t.expected;
        tj["output"]     = t.output;
        tj["passed"]     = t.passed;
        tj["timeout"]    = t.timeout;
        tj["exitCode"]   = t.exitCode;
        tj["execTimeMs"] = t.execTimeMs;
        testsArr.push_back(tj);
    }
    runJson["tests"] = testsArr;

    // 2) Prompt para el modelo
    std::ostringstream prompt;
    prompt
        << "Eres un analizador de soluciones estilo LeetCode.\n"
        << "NO des la solucion completa ni el codigo final.\n"
        << "Analiza el siguiente problema, el codigo del estudiante y los resultados de ejecucion.\n\n"
        << "ENUNCIADO DEL PROBLEMA:\n"
        << "-----------------------\n"
        << problem.statement << "\n\n"
        << "CODIGO DEL ESTUDIANTE (C++):\n"
        << "----------------------------\n"
        << code << "\n\n"
        << "RESULTADOS DEL MOTOR DE EVALUACION (JSON):\n"
        << "------------------------------------------\n"
        << runJson.dump(2) << "\n\n"
        << "Tu tarea:\n"
        << "- Analiza la situacion y prepara feedback y pistas.\n"
        << "- NO escribas explicaciones fuera del JSON.\n"
        << "- NO uses bloques de codigo, ni ```json, ni texto anterior o posterior.\n"
        << "- Devuelve EXCLUSIVAMENTE un JSON con este formato EXACTO, sin nada mas:\n"
        << "{\n"
        << "  \"feedback\": \"texto explicativo\",\n"
        << "  \"hints\": [\"pista1\", \"pista2\"]\n"
        << "}\n";

    // 3) Payload para Ollama (respuesta no streaming)
    json payload;
    payload["model"]  = "llama3.1";   // ya lo tienes descargado
    payload["prompt"] = prompt.str();
    payload["stream"] = false;

    // 4) Cliente HTTP hacia Ollama
    httplib::Client cli("localhost", 11434);

    auto res = cli.Post("/api/generate",
                        payload.dump(),
                        "application/json");

    if (!res) {
        std::cerr << "No se pudo conectar a Ollama en localhost:11434\n";
        out.feedback = "No se pudo contactar al modelo local de IA (Ollama).";
        out.hints = { "Verifica que Ollama este corriendo en tu maquina." };
        return out;
    }

    if (res->status != 200) {
        std::cerr << "Ollama devolvio HTTP " << res->status << "\n";
        std::cerr << "Body: " << res->body << "\n";
        out.feedback = "El modelo local devolvio un error al generar el analisis.";
        out.hints = { "Revisa los logs de Ollama.", "Verifica que el modelo llama3.1 exista y funcione." };
        return out;
    }

    // 5) Parsear la respuesta de Ollama (stream=false → un solo JSON)
    json respJson;
    try {
        respJson = json::parse(res->body);
    } catch (...) {
        out.feedback = "El modelo local respondio, pero no devolvio JSON valido (capa 1).";
        out.hints = { "Revisa el formato de respuesta de Ollama." };
        return out;
    }

    std::string modelText = respJson.value("response", "");

    if (modelText.empty()) {
        out.feedback = "El modelo local no devolvio contenido en el campo 'response'.";
        out.hints = { "Revisa el prompt enviado a Ollama." };
        return out;
    }

    // 6) Intentar extraer un JSON valido desde modelText
    std::string jsonCandidate = modelText;

    // Caso 1: viene envuelto en ```json ... ```
    {
        const std::string fence = "```json";
        auto posFence = jsonCandidate.find(fence);
        if (posFence != std::string::npos) {
            // Buscar la primera llave '{' después de ```json
            auto posOpen = jsonCandidate.find('{', posFence);
            auto posClose = jsonCandidate.rfind('}');
            if (posOpen != std::string::npos && posClose != std::string::npos && posClose > posOpen) {
                jsonCandidate = jsonCandidate.substr(posOpen, posClose - posOpen + 1);
            }
        }
    }

    // Caso 2: si no había ```json```, recortamos desde primera '{' hasta última '}'
    {
        auto posOpen = jsonCandidate.find('{');
        auto posClose = jsonCandidate.rfind('}');
        if (posOpen != std::string::npos && posClose != std::string::npos && posClose > posOpen) {
            jsonCandidate = jsonCandidate.substr(posOpen, posClose - posOpen + 1);
        }
    }

    try {
        json coach = json::parse(jsonCandidate);
        out.feedback = coach.value("feedback", "Sin feedback.");
        if (coach.contains("hints") && coach["hints"].is_array()) {
            for (auto& h : coach["hints"]) {
                out.hints.push_back(h.get<std::string>());
            }
        }
        if (out.hints.empty()) {
            out.hints.push_back("Revisa tu solucion y prueba con casos adicionales.");
        }
    } catch (...) {
        // Si no logro parsear como JSON, devolvemos el texto crudo
        out.feedback = "El modelo local respondio, pero no devolvio JSON valido (capa 2).\n\nRespuesta cruda:\n" + modelText;
        out.hints = { "Ajusta el prompt del analizador para que devuelva JSON bien formado." };
    }

    // Siempre devolvemos algo
    return out;
}



