#include <QCoreApplication>
#include <QDebug>
#include <QUtf8StringView>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const QUtf8StringView utf8 = u8"UTF-8 sample";
    qDebug() << utf8.toString();
    return 0;
}
