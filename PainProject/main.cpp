#include <QApplication>
#include "mainwindow.h"

    int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("Qt Paint");
    QApplication::setOrganizationName("PaintApp");

    MainWindow window;
    window.show();

    return app.exec();
}
