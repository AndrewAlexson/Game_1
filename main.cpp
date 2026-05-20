#include "widget.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    //for git
    QApplication a(argc, argv);
   // QApplication::setKeyboardInputInterval(1);
    Widget w;
    w.show();
    return a.exec();
}
