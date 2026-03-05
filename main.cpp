// #include "mainwidget.h"
#include "enterwidget.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // MainWidget w;
    EnterWidget enterWidget;
    enterWidget.show();

    return a.exec();
}
