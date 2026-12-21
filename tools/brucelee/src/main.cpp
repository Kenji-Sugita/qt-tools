#include "quotewindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("Bruce Lee Quotes"));
    QuoteWindow window;
    window.show();
    return app.exec();
}
