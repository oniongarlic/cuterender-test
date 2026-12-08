#include "QtQuickRenderer.h"

#include <QQuickWindow>
#include <QQuickRenderControl>
#include <QQuickRenderTarget>
#include <QQuickItem>
#include <QQmlEngine>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlError>
#include <QDebug>

QtQuickRenderer::QtQuickRenderer(QObject *parent)
    : QObject(parent)
{
    QQuickWindow::setGraphicsApi(QSGRendererInterface::OpenGL);
}

QtQuickRenderer::~QtQuickRenderer()
{
    delete m_window;
    delete m_renderControl;

    delete m_depthBuffer;
    delete m_rt;
    delete m_ad;
}

bool QtQuickRenderer::initialize(const QUrl &qmlFile, const QSize &resolution, QObject *model)
{
    qDebug("initialize");
    m_error.clear();

    if (m_window) {
        m_error = "Renderer already initialized";
        return false;
    }

    m_ad=new AnimationDriver(this);
    m_ad->install();

    if (!resolution.isValid() || resolution.isEmpty()) {
        m_error = "Invalid rendering resolution";
        return false;
    }

    m_resolution = resolution;
    m_renderControl = new QQuickRenderControl(this);

    m_window = new QQuickWindow(m_renderControl);
    m_window->setColor(Qt::transparent);
    m_window->setGeometry(QRect(QPoint(0, 0), resolution));
    m_window->contentItem()->setSize(resolution);

    if (!m_renderControl->initialize()) {
        m_error = "Render control initialization failed";
        return false;
    }

    m_rhi = m_renderControl->rhi();
    if (!m_rhi) {
        m_error = "Could not obtain QRhi";
        return false;
    }

    m_texture = m_rhi->newTexture(QRhiTexture::RGBA8, resolution, 1, QRhiTexture::RenderTarget| QRhiTexture::UsedAsTransferSource);
    if (!m_texture->create()) {
        m_error = "Could not create RGBA texture";
        return false;
    }

    m_depthBuffer = m_rhi->newRenderBuffer(QRhiRenderBuffer::DepthStencil, resolution);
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

    if (model) {
        m_engine->rootContext()->setContextProperty("graphicsModel", model);
    }

    // Load QML.
    QQmlComponent component(m_engine, qmlFile);

    if (component.isError()) {
        m_error = component.errorString();
        return false;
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
    m_rootItem->setSize(resolution);

    if (!m_renderControl->initialize()) {
        m_error = "QQuickRenderControl initialization failed";
        return false;
    }

    m_window->setRenderTarget(QQuickRenderTarget::fromRhiRenderTarget(m_rt));

    return true;
}

bool QtQuickRenderer::renderFrame()
{
    if (!m_renderControl || !m_window) {
        m_error = "Renderer not initialized";
        return false;
    }

    m_renderControl->polishItems(); 
    m_renderControl->beginFrame();
    m_renderControl->sync();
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

    return true;
}

bool QtQuickRenderer::saveFrame(const QString &filename)
{
    if (!m_image.save(filename, "PNG")) {
        m_error = "Failed to save image: " + filename;
        return false;
    }

    return true;
}

QImage QtQuickRenderer::image() const
{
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

int QtQuickRenderer::renderFrames(int frames, bool save)
{
    for (int i = 0; i < frames; ++i) {
        if (!renderFrame())
            return false;

        if (save) {
            if (!saveFrame(QString("frame_%1.png").arg(m_frames))) {
                qCritical() << errorString();
                return 1;
            }
        }

        m_frames++;
        qDebug() << m_frames;
        //QCoreApplication::processEvents();
        m_ad->advance();
    }
    return 0;
}