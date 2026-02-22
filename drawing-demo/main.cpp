#include "paintercontroller.h"
#include "screensizeprovider.h"
#include <inkview.h>
#include <QDebug>
#include <QFont>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

int main(int argc, char *argv[])
{
    InitInkview(ACTIVETASK);

    qmlRegisterSingletonType<ScreenSizeProvider>("com.pocketbook.examples",
                                                 1,
                                                 0,
                                                 "ScreenSizeProvider",
                                                 [](QQmlEngine *, QJSEngine *) {
                                                     return dynamic_cast<QObject *>(
                                                         new ScreenSizeProvider());
                                                 });

    qmlRegisterType<PainterController>("com.pocketbook.examples", 1, 0, "PainterController");

    setenv("QT_QPA_PLATFORM", "pocketbook2", 1);

    QGuiApplication app(argc, argv);

    PainterController painterController;

    QLocale::setDefault(QLocale(QString(std::getenv("LANG"))));
    app.setFont(QFont(QString::fromUtf8(iv_get_default_font(FONT_FAMILY))));

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("painterController", &painterController);
    engine.load(QUrl("qrc:/main.qml"));

    return app.exec();
}
