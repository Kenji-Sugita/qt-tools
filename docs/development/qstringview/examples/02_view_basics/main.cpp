#include <QCoreApplication>
#include <QDebug>
#include <QString>
#include <QStringView>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const QString text = QStringLiteral("Hello QStringView");
    const QStringView view{text};
    qDebug() << "size =" << view.size() << "text =" << view;

    return 0;
}
