#include "ProblemViewModel.h"
#include "../services/ApiClient.h"

#include <QDebug>

using namespace cc::vm;
using cc::dto::ProblemSummary;
using cc::dto::ProblemDetail;

ProblemViewModel::ProblemViewModel(QObject* parent)
    : QObject(parent)
{
    // Cliente HTTP hacia el backend
    api_ = new ApiClient(this);

    connect(api_, &ApiClient::problemListReady,
            this, &ProblemViewModel::onProblemListReceived);

    connect(api_, &ApiClient::problemDetailReady,
            this, &ProblemViewModel::onProblemDetailReceived);

    connect(api_, &ApiClient::apiError,
            this, &ProblemViewModel::onApiError);
}

// ----------------------
//   MODO MOCK (local)
// ----------------------
void ProblemViewModel::loadMock() {
    list_.clear();

    ProblemSummary a;
    a.id = "two-sum";
    a.title = "Two Sum";
    a.difficulty = "Easy";
    a.tags = {"array", "hash"};
    list_.push_back(a);

    ProblemSummary b;
    b.id = "merge-intervals";
    b.title = "Merge Intervals";
    b.difficulty = "Medium";
    b.tags = {"intervals", "sorting"};
    list_.push_back(b);

    ProblemSummary c;
    c.id = "word-ladder";
    c.title = "Word Ladder";
    c.difficulty = "Hard";
    c.tags = {"bfs", "graph"};
    list_.push_back(c);

    emit problemsReady(list_);

    if (!list_.isEmpty()) {
        setCurrentById(list_.first().id);
    }
}

// ----------------------
//   API REAL
// ----------------------
void ProblemViewModel::loadFromApi() {
    if (!api_) return;
    api_->fetchProblemList();
}

void ProblemViewModel::onProblemListReceived(const QVector<ProblemSummary>& list) {
    list_ = list;
    emit problemsReady(list_);

    if (!list_.isEmpty()) {
        // Pedimos detalle del primero
        setCurrentById(list_.first().id);
    }
}

void ProblemViewModel::onProblemDetailReceived(const ProblemDetail& detail) {
    current_ = detail;
    emit currentProblemChanged(current_);
}

void ProblemViewModel::onApiError(const QString& msg) {
    qWarning() << "[ProblemViewModel] API error:" << msg;
    // Aquí podrías emitir una señal hacia MainWindow para mostrar un QMessageBox
}

// ----------------------
//   Selección actual
// ----------------------
void ProblemViewModel::setCurrentById(const QString& id) {
    if (id.isEmpty()) return;

    // Actualizamos rápido con lo que ya tenemos en la lista
    ProblemDetail d;
    d.id = id;

    for (const auto& p : list_) {
        if (p.id == id) {
            d.title      = p.title;
            d.difficulty = p.difficulty;
            d.tags       = p.tags;
            break;
        }
    }

    d.statementHtml = "<p>Cargando enunciado...</p>";
    d.examples = {};

    current_ = d;
    emit currentProblemChanged(current_);

    // Y pedimos al backend el detalle real
    if (api_) {
        api_->fetchProblemDetail(id);
    }
}

void ProblemViewModel::setCurrentIndex(int index) {
    if (index < 0 || index >= list_.size()) return;
    setCurrentById(list_[index].id);
}
