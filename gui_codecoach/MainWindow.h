#ifndef CODECOACH_MAINWINDOW_H
#define CODECOACH_MAINWINDOW_H

#include <QMainWindow>

class ProblemListWidget;
class ProblemDetailWidget;
class CodeEditorWidget;
class RunResultsWidget;
class CoachFeedbackWidget;

namespace cc::vm {
    class ProblemViewModel;
}

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private:
    void setupLayout();
    void connectSignals();
    void loadInitialData();

    // ViewModels
    cc::vm::ProblemViewModel* problemVm_ = nullptr;

    // Widgets
    ProblemListWidget*    problemList_   = nullptr;
    ProblemDetailWidget*  problemDetail_ = nullptr;
    CodeEditorWidget*     codeEditor_    = nullptr;
    RunResultsWidget*     runResults_    = nullptr;
    CoachFeedbackWidget*  coachWidget_   = nullptr;
};

#endif
