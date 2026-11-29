#include <QCoreApplication>
#include <QDebug>
#include <QString>
#include <QStringTokenizer>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const QString csv = QStringLiteral("a,b,c");
    for (const auto token : QStringTokenizer{csv, u','}) {
        qDebug() << token;
    }
    return 0;
}
