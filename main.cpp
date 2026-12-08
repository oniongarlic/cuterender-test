#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QDebug>
 #include <QQmlContext>
#include "qtquickrenderer.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQuickWindow::setDefaultAlphaBuffer(true);
    QObject model;

    //QThread rt;
    QtQuickRenderer renderer;
    //renderer.moveToThread(&rt);

    if (!renderer.initialize(QUrl("qrc:/qt/qml/rendercutest/Sandbox.qml"), QSize(1920, 1080), &model)) {
        qCritical() << renderer.errorString();
        return 1;
    }

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.rootContext()->setContextProperty("ofRenderer", &renderer);

    engine.loadFromModule("rendercutest", "Main");

    return QGuiApplication::exec();
}
