#ifndef CODECOACH_COACHFEEDBACKWIDGET_H
#define CODECOACH_COACHFEEDBACKWIDGET_H

#include <QTextBrowser>
#include <QStringList>

class CoachFeedbackWidget : public QTextBrowser {
    Q_OBJECT
public:
    explicit CoachFeedbackWidget(QWidget* parent = nullptr);

public slots:
    void render(const QString& feedback, const QStringList& hints);
};

#endif
