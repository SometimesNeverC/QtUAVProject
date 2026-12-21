#include "mainwindow.h"

#include <QApplication>
#include <QWebEngineSettings>
#include <QByteArray>


int main(int argc, char *argv[])
{

    //Q_INIT_RESOURCE(htmlResource);
    // 屏蔽网页日志信息
    // qputenv("QTWEBENGINE_CHROMIUM_FLAGS", "--log-level=3");
    // QCoreApplication::setAttribute(Qt::AA_ShareOpenGLContexts);
    QApplication a(argc, argv);

    MainWindow w;
    w.show();
    return a.exec();
}
