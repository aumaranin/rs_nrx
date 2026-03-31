#include "nrxgui.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    NrxGui w;
    w.show();

    return a.exec();
}
