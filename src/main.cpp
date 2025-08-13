#include <QApplication>
#include <widget.h>

auto main(int argc, char *argv[]) -> int {
    QApplication app(argc, argv);
    Widget window;
    window.show();
    return QApplication::exec();
}