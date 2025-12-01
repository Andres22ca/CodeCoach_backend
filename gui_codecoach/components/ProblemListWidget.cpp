#include "ProblemListWidget.h"

ProblemListWidget::ProblemListWidget(QWidget* parent)
    : QListWidget(parent)
{
    connect(this, &QListWidget::currentRowChanged,
            this, &ProblemListWidget::onCurrentRowChanged);
}

void ProblemListWidget::setProblems(const QVector<cc::dto::ProblemSummary>& list) {
    clear();
    for (const auto& p : list) {
        auto* item = new QListWidgetItem(this);
        item->setText(QString("%1 (%2)").arg(p.title, p.difficulty));
        item->setData(Qt::UserRole, p.id);
        addItem(item);
    }
    if (count() > 0) {
        setCurrentRow(0);
    }
}

void ProblemListWidget::onCurrentRowChanged(int row) {
    if (row < 0) return;
    auto* item = this->item(row);
    if (!item) return;
    const QString id = item->data(Qt::UserRole).toString();
    emit problemSelected(id);
}
