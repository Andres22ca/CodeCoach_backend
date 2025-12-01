#include <QApplication>
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QApplication::setApplicationName("CodeCoach");
    QApplication::setOrganizationName("TEC");

    MainWindow w;
    w.resize(1200, 800);
    w.show();

    return app.exec();
}
