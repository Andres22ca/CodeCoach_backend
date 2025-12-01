#include "RunResultsWidget.h"

RunResultsWidget::RunResultsWidget(QWidget* parent)
    : QTextBrowser(parent)
{
}

void RunResultsWidget::render(const cc::dto::RunResults& r) {
    QString html;
    html += "<h2>Resultados de ejecucion</h2>";
    html += "<p><b>Status:</b> " + r.status.toHtmlEscaped() + "<br>";
    html += "<b>Mensaje:</b> " + r.message.toHtmlEscaped() + "<br>";
    html += QString("<b>Tests:</b> %1 pasados / %2 fallados (total %3) en %4 ms</p>")
            .arg(r.passed)
            .arg(r.failed)
            .arg(r.totalTests)
            .arg(r.totalTimeMs);

    if (!r.compileError.isEmpty()) {
        html += "<h3>Error de compilacion</h3><pre>" +
                r.compileError.toHtmlEscaped() + "</pre>";
    }

    html += "<h3>Detalle de tests</h3><ul>";
    for (const auto& t : r.tests) {
        html += "<li><b>Input:</b> <pre>" + t.input.toHtmlEscaped() + "</pre>"
                "<b>Esperado:</b> <pre>" + t.expected.toHtmlEscaped() + "</pre>"
                "<b>Output:</b> <pre>" + t.output.toHtmlEscaped() + "</pre>"
                "<b>OK:</b> " + QString(t.passed ? "true" : "false") +
                ", <b>Timeout:</b> " + QString(t.timeout ? "true" : "false") +
                QString(", <b>Tiempo:</b> %1 ms").arg(t.execTimeMs) +
                "</li>";
    }
    html += "</ul>";

    setHtml(html);
}
