#include "renderthread.h"

renderthread::renderthread(QObject *parent)
    : QObject{parent}
{
    qDebug("renderthread");
}

renderthread::~renderthread()
{
    qDebug("~renderthread");

    m_thread.quit();
    m_thread.wait();
}

void renderthread::startWorker()
{
    qDebug("startWorker");
    m_renderer=new QtQuickRenderer(QUrl("qrc:/qt/qml/rendercutest/Sandbox.qml"));
    m_renderer->setFps(m_fps);
    m_renderer->moveToThread(&m_thread);

    connect(&m_thread, &QThread::finished, m_renderer, &QObject::deleteLater);
    connect(&m_thread, &QThread::started, m_renderer, &QtQuickRenderer::start);
    connect(this, &renderthread::requestRenderFrames, m_renderer, &QtQuickRenderer::doRenderFrames);

    m_thread.setObjectName("RenderWorkerThread");
    m_thread.start();
}

void renderthread::renderFrames(int frames)
{
    if (m_renderer)
        emit requestRenderFrames(frames);
}

QImage renderthread::getFrame(int frame)
{
    return m_renderer->image();
}

void renderthread::setFps(int fps)
{
    m_fps=fps;
    if (m_renderer)
        m_renderer->setFps(m_fps);
}
