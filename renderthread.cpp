#include "renderthread.h"

renderthread::renderthread(QObject *parent)
    : QObject{parent}
{
    qDebug("renderthread");

    m_size.setHeight(1080);
    m_size.setWidth(1920);

    m_vff=new QVideoFrameFormat(m_size, QVideoFrameFormat::Format_BGRA8888_Premultiplied);
    m_vff->setStreamFrameRate(m_fps);
}

renderthread::~renderthread()
{
    qDebug("~renderthread");

    m_thread.quit();
    m_thread.wait();
}

void renderthread::setVideoSink(QObject *videosink)
{
    if (videosink==nullptr) {
        m_videosink=nullptr;
        return;
    }

    m_videosink = qobject_cast<QVideoSink*>(videosink);
    if (!m_videosink) {
        qWarning("Invalid video sink set");
        return;
    }

    emit videoSinkChanged();
}

QObject *renderthread::getVideoSink() const
{
    return m_videosink;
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

    connect(m_renderer, &QtQuickRenderer::frameRendered, this, &renderthread::frameRendered);

    m_thread.setObjectName("RenderWorkerThread");
    m_thread.start();
}

void renderthread::frameRendered()
{
    // QVideoFrame vf(*m_vff);

    QVideoFrame vf(m_renderer->image());

    if (m_videosink) {
        m_videosink->setVideoFrame(vf);
    }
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
