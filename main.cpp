#include "imagestudio.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    imagestudio w;
    w.show();
    return QApplication::exec();
}
