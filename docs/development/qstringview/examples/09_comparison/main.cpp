#include <QCoreApplication>
#include <QDebug>
#include <QStringView>
#include <QUtf8StringView>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const QStringView utf16 = u"Qt";
    const QUtf8StringView utf8 = "Qt";
    qDebug() << (utf16 == utf8);
    return 0;
}
