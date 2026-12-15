#pragma once

#include <QObject>
#include <QImage>
#include <QSize>
#include <QUrl>
#include <QString>
#include <QQuickRenderControl>
#include <QQuickRenderTarget>
#include <QAnimationDriver>
#include <QMutex>
#include <QVariant>
#include <qqmlintegration.h>
#include <rhi/qrhi.h>

class QQmlEngine;
class QQuickRenderControl;
class QQuickWindow;
class QQuickItem;

class AnimationDriver : public QAnimationDriver
{
public:
    AnimationDriver(QObject *parent = nullptr)
        : QAnimationDriver(parent),
        m_step(33)
    {
    }

    void setStep(int milliseconds)
    {
        m_step = milliseconds;
        qDebug() << m_step;
    }

    void setFps(int fps)
    {
        setStep(1000/fps);
    }

    void resume() {
        m_running=true;
    }

    void pause() {
        m_running=false;
    }

    void advance() override
    {
        if (!m_running)
            return;
        m_elapsed += m_step;
        advanceAnimation();
    }

    qint64 elapsed() const override
    {
        return m_elapsed;
    }

private:
    int m_step;
    bool m_running = false;
    qint64 m_elapsed = 0;
};

class QtQuickRenderer : public QObject
{
    Q_OBJECT
public:
    explicit QtQuickRenderer(const QUrl &file, QObject *parent = nullptr);
    ~QtQuickRenderer() override;

    bool initialize();

    void setResolution(const QSize resolution);
    void setFps(int fps);

    QImage image();
    QSize resolution() const;
    QString errorString() const;

    bool setItemProperty(const char *name, const QVariant &value);
    QVariant itemProperty(const char *name) const;

    bool renderFrame();
    bool saveFrame(const QString &filename);
    int renderFrames(uint frames, bool save);

    bool setComponent(const QUrl qml);
    void setContext(QObject *ctx);

signals:
    void error(QString msg);
    void frameRendered();

public slots:
    void start();
    void doRenderFrames(int frames);

private:
    QQmlEngine *m_engine = nullptr;
    QQuickRenderControl *m_renderControl = nullptr;
    QQuickWindow *m_window = nullptr;

    QUrl m_qml;

    QQuickItem *m_rootItem = nullptr;

    QObject *m_obj=nullptr;

    QMutex mutex;

    QImage m_image;
    QString m_error;
    QSize m_resolution;
    int m_fps=30;

    QRhi *m_rhi = nullptr;
    QRhiTexture *m_texture = nullptr;
    QRhiRenderBuffer *m_depthBuffer = nullptr;
    QRhiTextureRenderTarget *m_rt = nullptr;
    QRhiRenderPassDescriptor *m_rpDesc = nullptr;
    QRhiTextureRenderTargetDescription *m_trtd = nullptr;

    QList<QImage> m_frames;

    AnimationDriver *m_ad = nullptr;
    int m_framecount=0;
};