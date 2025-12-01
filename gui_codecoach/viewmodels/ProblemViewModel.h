#ifndef CODECOACH_PROBLEMVIEWMODEL_H
#define CODECOACH_PROBLEMVIEWMODEL_H

#include <QObject>
#include <QVector>
#include "../dto/ProblemSummary.h"
#include "../dto/ProblemDetail.h"

class ApiClient; // forward

namespace cc::vm {

    class ProblemViewModel : public QObject {
        Q_OBJECT        // <<<<<< IMPORTANTE

    public:
        explicit ProblemViewModel(QObject* parent = nullptr);

        // Versión mock (por si quieres seguir probando sin backend)
        void loadMock();

    public slots:
        // Cargar desde el REST API real
        void loadFromApi();

        void setCurrentById(const QString& id);
        void setCurrentIndex(int index);

        // Callbacks desde ApiClient
        void onProblemListReceived(const QVector<cc::dto::ProblemSummary>& list);
        void onProblemDetailReceived(const cc::dto::ProblemDetail& detail);
        void onApiError(const QString& msg);

        signals:
            void problemsReady(const QVector<cc::dto::ProblemSummary>& list);
        void currentProblemChanged(const cc::dto::ProblemDetail& detail);

    private:
        QVector<cc::dto::ProblemSummary> list_;
        cc::dto::ProblemDetail current_;
        ApiClient* api_ = nullptr;
    };

} // namespace cc::vm

#endif // CODECOACH_PROBLEMVIEWMODEL_H
