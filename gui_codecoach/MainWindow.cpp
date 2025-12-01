#include "MainWindow.h"

#include <QWidget>
#include <QSplitter>
#include <QTabWidget>
#include <QVBoxLayout>

#include "components/ProblemListWidget.h"
#include "components/ProblemDetailWidget.h"
#include "components/CodeEditorWidget.h"
#include "components/RunResultsWidget.h"
#include "components/CoachFeedbackWidget.h"
#include "viewmodels/ProblemViewModel.h"

using cc::vm::ProblemViewModel;

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    problemVm_ = new ProblemViewModel(this);
    setupLayout();
    connectSignals();
    loadInitialData();
}

MainWindow::~MainWindow() = default;

void MainWindow::setupLayout() {
    auto* central = new QWidget(this);
    auto* mainLayout = new QVBoxLayout(central);

    auto* splitter = new QSplitter(Qt::Horizontal, central);

    // Panel izquierdo: lista de problemas
    problemList_ = new ProblemListWidget(splitter);

    // Panel derecho: tabs
    auto* rightWidget = new QWidget(splitter);
    auto* rightLayout = new QVBoxLayout(rightWidget);
    auto* tabs = new QTabWidget(rightWidget);

    problemDetail_ = new ProblemDetailWidget(tabs);
    codeEditor_    = new CodeEditorWidget(tabs);
    runResults_    = new RunResultsWidget(tabs);
    coachWidget_   = new CoachFeedbackWidget(tabs);

    tabs->addTab(problemDetail_, tr("Enunciado"));
    tabs->addTab(codeEditor_,    tr("Editor"));
    tabs->addTab(runResults_,    tr("Resultados"));
    tabs->addTab(coachWidget_,   tr("Coach"));

    rightLayout->addWidget(tabs);
    rightWidget->setLayout(rightLayout);

    splitter->addWidget(problemList_);
    splitter->addWidget(rightWidget);
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 3);

    mainLayout->addWidget(splitter);
    central->setLayout(mainLayout);
    setCentralWidget(central);
}

void MainWindow::connectSignals() {
    // VM -> lista
    connect(problemVm_, &ProblemViewModel::problemsReady,
            problemList_, &ProblemListWidget::setProblems);

    // lista -> VM (cambio de problema actual)
    connect(problemList_, &ProblemListWidget::problemSelected,
            problemVm_, &ProblemViewModel::setCurrentById);

    // VM -> detalle
    connect(problemVm_, &ProblemViewModel::currentProblemChanged,
            problemDetail_, &ProblemDetailWidget::render);
}

void MainWindow::loadInitialData() {
    problemVm_->loadMock();
}
