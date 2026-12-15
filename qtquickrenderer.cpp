#include "qtquickrenderer.h"

#include <QQuickWindow>
#include <QQuickRenderControl>
#include <QQuickRenderTarget>
#include <QQuickItem>
#include <QQmlEngine>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlError>
#include <QDebug>
#include <QMutexLocker>

QtQuickRenderer::QtQuickRenderer(const QUrl &file, QObject *parent)
    : QObject(parent)
{
#ifdef Q_OS_WIN32
    QQuickWindow::setGraphicsApi(QSGRendererInterface::Direct3D12);
#else
    QQuickWindow::setGraphicsApi(QSGRendererInterface::OpenGL);
#endif
    m_resolution.setWidth(1920);
    m_resolution.setHeight(1080);

    m_qml=file;
}

QtQuickRenderer::~QtQuickRenderer()
{
    delete m_window;
    delete m_renderControl;

    delete m_depthBuffer;
    delete m_rt;
    delete m_ad;
}

bool QtQuickRenderer::initialize()
{
    qDebug("initialize");
    m_error.clear();

    if (m_window) {
        m_error = "Renderer already initialized";
        return false;
    }

    m_ad=new AnimationDriver(this);
    m_ad->pause();
    //m_ad->install();
    m_ad->setFps(m_fps);

    m_renderControl = new QQuickRenderControl(this);

    m_window = new QQuickWindow(m_renderControl);
    m_window->setColor(Qt::transparent);
    m_window->setGeometry(QRect(QPoint(0, 0), m_resolution));
    m_window->contentItem()->setSize(m_resolution);

    if (!m_renderControl->initialize()) {
        m_error = "Render control initialization failed";
        return false;
    }

    m_rhi = m_renderControl->rhi();
    if (!m_rhi) {
        m_error = "Could not obtain QRhi";
        return false;
    }

    m_texture = m_rhi->newTexture(QRhiTexture::RGBA8, m_resolution, 1, QRhiTexture::RenderTarget| QRhiTexture::UsedAsTransferSource);
    if (!m_texture->create()) {
        m_error = "Could not create RGBA texture";
        return false;
    }

    m_depthBuffer = m_rhi->newRenderBuffer(QRhiRenderBuffer::DepthStencil, m_resolution);
    if (!m_depthBuffer->create()) {
        m_error = "Could not create depth buffer";
        return false;
    }

    m_trtd=new QRhiTextureRenderTargetDescription((QRhiColorAttachment(m_texture)));
    m_trtd->setDepthStencilBuffer(m_depthBuffer);

    m_rt=m_rhi->newTextureRenderTarget(*m_trtd);

    m_rpDesc=m_rt->newCompatibleRenderPassDescriptor();
    m_rt->setRenderPassDescriptor(m_rpDesc);
    if (!m_rt->create()) {
        m_error = "Could not create render target";
        return false;
    }

    m_engine = new QQmlEngine(this);
    if (!setComponent(m_qml))
        return false;

    if (!m_renderControl->initialize()) {
        m_error = "QQuickRenderControl initialization failed";
        return false;
    }

    m_window->setRenderTarget(QQuickRenderTarget::fromRhiRenderTarget(m_rt));

    qDebug("render thread up and running");

    return true;
}

bool QtQuickRenderer::setComponent(const QUrl qml)
{
    QQmlComponent component(m_engine, qml);

    if (component.isError()) {
        m_error = component.errorString();
        return false;
    }

    if (m_obj) {
        m_engine->rootContext()->setContextProperty("graphicsModel", m_obj);
    }

    QObject *rootObject = component.create();

    if (!rootObject) {
        m_error = component.errorString();
        return false;
    }

    m_rootItem = qobject_cast<QQuickItem *>(rootObject);

    if (!m_rootItem) {
        delete rootObject;
        m_error = "QML root object must be an Item";
        return false;
    }

    // Attach the root item to our offscreen window.
    m_rootItem->setParent(m_window);
    m_rootItem->setParentItem(m_window->contentItem());
    m_rootItem->setSize(m_resolution);

    m_rootItem->setProperty("active", true);

    return true;
}

bool QtQuickRenderer::setItemProperty(const char *name, const QVariant &value)
{
    if (!m_rootItem)
        return false;

    return m_rootItem->setProperty(name, value);
}

QVariant QtQuickRenderer::itemProperty(const char *name) const
{
    QVariant tmp;

    if (!m_rootItem)
        return tmp;

    return m_rootItem->property(name);
}

void QtQuickRenderer::setContext(QObject *ctx)
{
    m_obj=ctx;
}

void QtQuickRenderer::setResolution(const QSize resolution)
{
    if (!resolution.isValid() || resolution.isEmpty()) {
        qWarning() << "Invalid rendering resolution";
        return;
    }
    m_resolution = resolution;
}

void QtQuickRenderer::setFps(int fps)
{
    m_fps=fps;
    if (m_ad)
        m_ad->setFps(m_fps);
}

bool QtQuickRenderer::renderFrame()
{
    if (!m_renderControl || !m_window) {
        m_error = "Renderer not initialized";
        return false;
    }

    m_renderControl->polishItems(); 
    m_renderControl->beginFrame();
    bool c=m_renderControl->sync();

    qDebug() << "Scene changed" << c;

    m_renderControl->render();

    QRhi *rhi = m_renderControl->rhi();
    QRhiReadbackResult readResult;
    QRhiResourceUpdateBatch *readbackBatch = rhi->nextResourceUpdateBatch();
    readbackBatch->readBackTexture(m_texture, &readResult);
    m_renderControl->commandBuffer()->resourceUpdate(readbackBatch);

    m_renderControl->endFrame();

    QImage wrapperImage(reinterpret_cast<const uchar *>(readResult.data.constData()), readResult.pixelSize.width(), readResult.pixelSize.height(), QImage::Format_RGBA8888_Premultiplied);

    if (rhi->isYUpInFramebuffer())
        m_image = wrapperImage.flipped();
    else
        m_image = wrapperImage.copy();

    emit frameRendered();

    return true;
}

bool QtQuickRenderer::saveFrame(const QString &filename)
{
    QMutexLocker ml(&mutex);

    if (!m_image.save(filename, "PNG")) {
        m_error = "Failed to save image: " + filename;
        return false;
    }

    return true;
}

QImage QtQuickRenderer::image()
{
    QMutexLocker ml(&mutex);

    return m_image.copy();
}

QSize QtQuickRenderer::resolution() const
{
    return m_resolution;
}

QString QtQuickRenderer::errorString() const
{
    return m_error;
}

int QtQuickRenderer::renderFrames(uint frames, bool save)
{
    qDebug() << "Rendering " << frames;

    for (int i = 0; i < frames; ++i) {
        if (!renderFrame())
            return false;

        if (save) {
            if (!saveFrame(QString("frame_%1.png").arg(m_framecount))) {
                qCritical() << errorString();
                return 1;
            }
        }

        // m_frames.append(m_image);

        m_framecount++;
        qDebug() << m_framecount;        
        m_ad->advance();
        QCoreApplication::processEvents();
    }
    return 0;
}

void QtQuickRenderer::start()
{
    qDebug("thread start");
    if (!initialize()) {
        qWarning() << "Init failed" << m_error;
        return;
    }
    m_ad->resume();
}

void QtQuickRenderer::doRenderFrames(int frames)
{
    renderFrames(frames, false);
}