#include "renderthread.h"

CuteRenderer::CuteRenderer(QObject *parent)
    : QObject{parent}
{
    qDebug("renderthread");

    m_size.setHeight(1080);
    m_size.setWidth(1920);

    m_vff=new QVideoFrameFormat(m_size, QVideoFrameFormat::Format_BGRA8888_Premultiplied);
    m_vff->setStreamFrameRate(m_fps);
}

CuteRenderer::~CuteRenderer()
{
    qDebug("~renderthread");

    m_thread.quit();
    m_thread.wait();
}

void CuteRenderer::setVideoSink(QObject *videosink)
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

QObject *CuteRenderer::getVideoSink() const
{
    return m_videosink;
}

void CuteRenderer::startWorker()
{
    qDebug("startWorker");
    m_renderer=new QtQuickRenderer(QUrl("qrc:/qt/qml/rendercutest/Sandbox.qml"));
    m_renderer->setFps(m_fps);
    m_renderer->setResolution(m_size);
    m_renderer->moveToThread(&m_thread);

    connect(&m_thread, &QThread::finished, m_renderer, &QObject::deleteLater);
    connect(&m_thread, &QThread::started, m_renderer, &QtQuickRenderer::start);
    connect(this, &CuteRenderer::requestRenderFrames, m_renderer, &QtQuickRenderer::doRenderFrames);

    connect(m_renderer, &QtQuickRenderer::frameRendered, this, &CuteRenderer::requestedFrameRendered);

    m_thread.setObjectName("RenderWorkerThread");
    m_thread.start();
}

void CuteRenderer::requestedFrameRendered()
{
    QMutexLocker ml(&m_mutex);

    QVideoFrame vf(m_renderer->image());

    if (m_videosink) {
        m_videosink->setVideoFrame(vf);
    }

    emit frameRendered();
}

void CuteRenderer::renderFrames(int frames)
{
    if (m_renderer)
        emit requestRenderFrames(frames);
}

void CuteRenderer::setResolution(const QSize size)
{
    m_size=size;
}

QImage CuteRenderer::getFrame(int frame)
{
     QMutexLocker ml(&m_mutex);

    return m_renderer->image();
}

bool CuteRenderer::setItemProperty(const QString name, const QVariant &value)
{
     QMutexLocker ml(&m_mutex);

    if (!m_renderer)
        return false;

    return m_renderer->setItemProperty(name.toLocal8Bit(), value);
}

QVariant CuteRenderer::itemProperty(const QString name)
{
    QMutexLocker ml(&m_mutex);

    if (!m_renderer)
        return false;

    return m_renderer->itemProperty(name.toLocal8Bit());
}

void CuteRenderer::setFps(int fps)
{
    QMutexLocker ml(&m_mutex);

    m_fps=fps;
    if (m_renderer)
        m_renderer->setFps(m_fps);
}
