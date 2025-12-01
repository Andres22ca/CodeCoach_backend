#ifndef CODECOACH_APICLIENT_H
#define CODECOACH_APICLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include "../dto/ProblemSummary.h"
#include "../dto/ProblemDetail.h"

class ApiClient : public QObject {
    Q_OBJECT        // <<<<<< IMPORTANTE

public:
    explicit ApiClient(QObject* parent = nullptr);

    // Llamadas al Problem Manager
    void fetchProblemList();                     // GET /problems
    void fetchProblemDetail(const QString& id);  // GET /problems/{id}

    signals:
        void problemListReady(const QVector<cc::dto::ProblemSummary>& list);
    void problemDetailReady(const cc::dto::ProblemDetail& detail);
    void apiError(const QString& msg);

private slots:
    void onReplyFinished(QNetworkReply* reply);

private:
    QNetworkAccessManager manager_;
};

#endif // CODECOACH_APICLIENT_H
