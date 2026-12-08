#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QDebug>
#include <QQmlContext>
#include "qtquickrenderer.h"

#include "renderthread.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQuickWindow::setDefaultAlphaBuffer(true);
    QObject model;

    renderthread rt;
    rt.startWorker();

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.rootContext()->setContextProperty("ofRenderer", &rt);

    engine.loadFromModule("rendercutest", "Main");

    return QGuiApplication::exec();
}
