#include <QGuiApplication>
#include <QQmlApplicationEngine>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("ChatInstructor"));
    QQmlApplicationEngine engine;
    engine.loadFromModule("ChatInstructor", "Main");
    if (engine.rootObjects().isEmpty())
        return 1;
    return app.exec();
}
