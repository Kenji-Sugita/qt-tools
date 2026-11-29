#include <QByteArray>
#include <QByteArrayView>
#include <QCoreApplication>
#include <QDebug>

static void inspect(QByteArrayView bytes)
{
    qDebug() << "size =" << bytes.size() << "data =" << bytes;
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const QByteArray payload("abc");
    inspect(payload);
    return 0;
}
