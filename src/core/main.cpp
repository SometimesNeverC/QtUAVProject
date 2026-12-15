#include "modulebase.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    modulebase w;
    w.show();
    return QApplication::exec();
}
