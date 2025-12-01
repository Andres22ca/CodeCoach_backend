#include "CoachFeedbackWidget.h"

CoachFeedbackWidget::CoachFeedbackWidget(QWidget* parent)
    : QTextBrowser(parent)
{
}

void CoachFeedbackWidget::render(const QString& feedback,
                                 const QStringList& hints)
{
    QString html;
    html += "<h2>Feedback del Coach</h2>";
    html += "<p>" + feedback.toHtmlEscaped().replace("\n", "<br>") + "</p>";

    if (!hints.isEmpty()) {
        html += "<h3>Pistas</h3><ul>";
        for (const auto& h : hints) {
            html += "<li>" + h.toHtmlEscaped() + "</li>";
        }
        html += "</ul>";
    }

    setHtml(html);
}
