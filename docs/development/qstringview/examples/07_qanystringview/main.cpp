#include <QAnyStringView>
#include <QCoreApplication>
#include <QDebug>

using namespace Qt::Literals::StringLiterals;

static void printText(QAnyStringView text)
{
    qDebug() << text.toString();
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    printText(u"utf16");
    printText("utf8");
    printText("latin1"_L1);
    return 0;
}
