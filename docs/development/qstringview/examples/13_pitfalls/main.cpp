#include <QByteArrayView>
#include <QCoreApplication>
#include <QDebug>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const QByteArrayView bytes("123", 3);
    qDebug() << "numeric bytes =" << bytes.toInt();
    return 0;
}
