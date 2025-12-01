#include "ApiClient.h"

#include <QNetworkRequest>
#include <QUrl>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStringList>

#include "../dto/ProblemSummary.h"
#include "../dto/ProblemDetail.h"

using cc::dto::ProblemSummary;
using cc::dto::ProblemDetail;

ApiClient::ApiClient(QObject* parent)
    : QObject(parent)
{
    // Cada vez que termina una request, cae aquí
    connect(&manager_, &QNetworkAccessManager::finished,
            this, &ApiClient::onReplyFinished);
}

// GET http://localhost:8080/problems
void ApiClient::fetchProblemList() {
    QNetworkRequest req(QUrl("http://localhost:8080/problems"));
    manager_.get(req);
}

// GET http://localhost:8080/problems/{id}
void ApiClient::fetchProblemDetail(const QString& id) {
    QNetworkRequest req(QUrl("http://localhost:8080/problems/" + id));
    manager_.get(req);
}

void ApiClient::onReplyFinished(QNetworkReply* reply) {
    const QUrl url = reply->request().url();
    const QString path = url.path();     // "/problems" o "/problems/{id}"

    if (reply->error() != QNetworkReply::NoError) {
        emit apiError(reply->errorString());
        reply->deleteLater();
        return;
    }

    const QByteArray data = reply->readAll();
    reply->deleteLater();

    QJsonParseError perr;
    QJsonDocument doc = QJsonDocument::fromJson(data, &perr);
    if (perr.error != QJsonParseError::NoError) {
        emit apiError(QString("JSON parse error: %1").arg(perr.errorString()));
        return;
    }

    // --------- /problems → lista de resúmenes ----------
    if (path == "/problems") {
        if (!doc.isArray()) {
            emit apiError("Se esperaba un arreglo JSON desde /problems");
            return;
        }

        QVector<ProblemSummary> list;
        QJsonArray arr = doc.array();
        list.reserve(arr.size());

        for (const QJsonValue& v : arr) {
            if (!v.isObject()) continue;
            QJsonObject o = v.toObject();

            ProblemSummary s;
            s.id         = o.value("id").toString();
            s.title      = o.value("title").toString();
            s.difficulty = o.value("difficulty").toString();

            QStringList tags;
            QJsonValue tagsVal = o.value("tags");
            if (tagsVal.isArray()) {
                for (const QJsonValue& tv : tagsVal.toArray()) {
                    tags.push_back(tv.toString());
                }
            }
            s.tags = tags;

            list.push_back(s);
        }

        emit problemListReady(list);
        return;
    }

    // --------- /problems/{id} → detalle ----------
    if (path.startsWith("/problems/")) {
        if (!doc.isObject()) {
            emit apiError("Se esperaba un objeto JSON desde /problems/{id}");
            return;
        }

        QJsonObject o = doc.object();
        ProblemDetail d;

        d.id         = o.value("id").toString();
        d.title      = o.value("title").toString();
        d.difficulty = o.value("difficulty").toString();

        // tags
        QStringList tags;
        QJsonValue tagsVal = o.value("tags");
        if (tagsVal.isArray()) {
            for (const QJsonValue& tv : tagsVal.toArray()) {
                tags.push_back(tv.toString());
            }
        }
        d.tags = tags;

        // statement → lo convertimos a HTML simple
        QString stmt = o.value("statement").toString();
        if (stmt.isEmpty()) {
            stmt = o.value("statementHtml").toString();
        }
        if (!stmt.isEmpty()) {
            QString html = stmt.toHtmlEscaped();
            html.replace("\n", "<br>");
            d.statementHtml = "<p>" + html + "</p>";
        } else {
            d.statementHtml = "<p>(Sin enunciado)</p>";
        }

        // Ejemplos desde tests
        QStringList examples;
        QJsonValue testsVal = o.value("tests");
        if (testsVal.isArray()) {
            for (const QJsonValue& tv : testsVal.toArray()) {
                if (!tv.isObject()) continue;
                QJsonObject tobj = tv.toObject();
                QString sample =
                    "input:\n" + tobj.value("input").toString() +
                    "\noutput:\n" + tobj.value("expectedOutput").toString();
                examples.push_back(sample);
            }
        }
        d.examples = examples;

        emit problemDetailReady(d);
        return;
    }

    // Si llega aquí, ruta desconocida
    emit apiError(QString("Respuesta de ruta desconocida: %1").arg(path));
}
