#include <QCoreApplication>
#include <QDebug>
#include <QString>
#include <QStringView>

static void printPrefix(QStringView view)
{
    qDebug() << view.first(5);
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const QString value = QStringLiteral("QStringView example");
    printPrefix(value);
    return 0;
}
