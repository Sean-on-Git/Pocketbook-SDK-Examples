#include <QGuiApplication>
#include <QFont>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QTextCodec>
#include <QUrl>
#include <QObject>

#include <inkview.h>

#include "pblocaldeviceinfoprovider.h"
#include "pbresourceimageprovider.h"
#include "pbtranslator.h"

int main(int argc, char *argv[])
{
    setenv("QT_QPA_PLATFORM", "pocketbook2", 1);
    setenv("QSG_RENDER_LOOP", "threaded", 1);

    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);

    QGuiApplication app(argc, argv);

    QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
    app.setFont(QString::fromUtf8(iv_get_default_font(FONT_FAMILY)));

    app.installTranslator(new pocketbook::utilities::PBTranslator());

    SetPanelType(0);

    QQmlApplicationEngine engine;

    engine.rootContext()->setContextProperty("LocalDeviceInfoProvider", &pocketbook::utilities::LocalDeviceInfoProvider::Instance());
    engine.addImageProvider("resource", new pocketbook::utilities::ResourceImageProvider());
    engine.addImageProvider("resource_inv", new pocketbook::utilities::ResourceImageProvider(true));

    const QUrl url(QStringLiteral("qrc:/qml/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
                         if (!obj && url == objUrl)
                             QCoreApplication::exit(-1);
                     }, Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
