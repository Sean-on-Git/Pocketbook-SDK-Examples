#include "orientationcontroller.h"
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
    SetDefaultOrientation(ORIENTATION_TYPE_SELF);

    qmlRegisterSingletonType<ScreenSizeProvider>("com.pocketbook.examples",
                                                 1,
                                                 0,
                                                 "ScreenSizeProvider",
                                                 [](QQmlEngine *, QJSEngine *) {
                                                     return dynamic_cast<QObject *>(
                                                         new ScreenSizeProvider());
                                                 });

    qmlRegisterType<OrientationController>("com.pocketbook.examples", 1, 0, "OrientationController");

    setenv("QT_QPA_PLATFORM", "pocketbook2", true);

    /**
     * @name SUPPORT_EVT_ORIENTATION - needed if you want to receive `EVT_ORIENTATION` event
     */
    setenv("SUPPORT_EVT_ORIENTATION", "YES", true);

    QGuiApplication app(argc, argv);

    OrientationController orientationController;

    QLocale::setDefault(QLocale(QString(std::getenv("LANG"))));
    app.setFont(QFont(QString::fromUtf8(iv_get_default_font(FONT_FAMILY))));

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("orientationController", &orientationController);
    engine.load(QUrl("qrc:/main.qml"));

    return app.exec();
}
