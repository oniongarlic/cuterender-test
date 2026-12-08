#pragma once

#include <QObject>
#include <QImage>
#include <QSize>
#include <QUrl>
#include <QString>
#include <QQuickRenderControl>
#include <QQuickRenderTarget>
#include <QAnimationDriver>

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
    }

    void advance() override
    {
        m_elapsed += m_step;
        advanceAnimation();
    }

    qint64 elapsed() const override
    {
        return m_elapsed;
    }

private:
    int m_step;
    qint64 m_elapsed = 0;
};

class QtQuickRenderer : public QObject
{
    Q_OBJECT

public:
    explicit QtQuickRenderer(QObject *parent = nullptr);
    ~QtQuickRenderer() override;

    bool initialize(const QUrl &qmlFile,
                    const QSize &resolution,
                    QObject *model = nullptr);

    QImage image() const;
    QSize resolution() const;
    QString errorString() const;

    Q_INVOKABLE bool renderFrame();
    Q_INVOKABLE bool saveFrame(const QString &filename);
    Q_INVOKABLE int renderFrames(int frames, bool save);

private:
    QQmlEngine *m_engine = nullptr;
    QQuickRenderControl *m_renderControl = nullptr;
    QQuickWindow *m_window = nullptr;

    QQuickItem *m_rootItem = nullptr;

    QImage m_image;
    QString m_error;
    QSize m_resolution;

    QRhi *m_rhi = nullptr;
    QRhiTexture *m_texture = nullptr;
    QRhiRenderBuffer *m_depthBuffer = nullptr;
    QRhiTextureRenderTarget *m_rt = nullptr;
    QRhiRenderPassDescriptor *m_rpDesc = nullptr;
    QRhiTextureRenderTargetDescription *m_trtd = nullptr;

    AnimationDriver *m_ad;
    int m_frames=0;
};