#include <QCoreApplication>
#include <QDebug>
#include <QLatin1StringView>

using namespace Qt::Literals::StringLiterals;

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const QLatin1StringView key = "Content-Type"_L1;
    qDebug() << key.size() << key;
    return 0;
}
