#include <QByteArray>
#include <QCoreApplication>
#include <QDebug>
#include <QAnyStringView>
#include <QByteArrayView>

static void handleText(QAnyStringView text)
{
    qDebug() << "text =" << text.toString();
}

static void handleBytes(QByteArrayView bytes)
{
    qDebug() << "bytes =" << bytes;
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const QByteArray data("payload");
    handleText("payload");
    handleBytes(data);
    return 0;
}
