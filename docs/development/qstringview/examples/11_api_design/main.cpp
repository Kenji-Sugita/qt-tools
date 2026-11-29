#include <QAnyStringView>
#include <QCoreApplication>
#include <QDebug>

static void logLabel(QAnyStringView label)
{
    qDebug() << label.toString();
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    logLabel(u"Start");
    logLabel("Stop");
    return 0;
}
