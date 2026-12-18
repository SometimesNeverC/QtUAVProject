#include "mainwindow.h"

#include <QApplication>
#include <QWebEngineSettings>
#include <QByteArray>


int main(int argc, char *argv[])
{

    Q_INIT_RESOURCE(htmlResource);
    QApplication a(argc, argv);

    MainWindow w;
    w.show();
    return a.exec();
}
