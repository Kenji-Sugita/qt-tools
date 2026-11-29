#include <QCoreApplication>
#include <QDebug>
#include <QLatin1StringView>
#include <QStringView>
#include <QUtf8StringView>

using namespace Qt::Literals::StringLiterals;

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const QStringView utf16 = u"Qt";
    const QUtf8StringView utf8 = "Qt";
    const QLatin1StringView latin1 = "Qt"_L1;

    qDebug() << utf16 << utf8.toString() << latin1;
    return 0;
}
