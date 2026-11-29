#include <QCoreApplication>
#include <QDebug>
#include <QString>
#include <QStringView>

static QString makeText()
{
    return QStringLiteral("owned text");
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const QString owned = makeText();
    const QStringView safeView{owned};
    qDebug() << safeView;
    return 0;
}
