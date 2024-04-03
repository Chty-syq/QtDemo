#include <QApplication>
#include "app.hpp"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    App app;
    app.Run();
    return QApplication::exec();
}
