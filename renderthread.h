#ifndef RENDERTHREAD_H
#define RENDERTHREAD_H

#include <QObject>
#include <QThread>
#include <QVideoFrameFormat>
#include <QVideoFrame>
#include <QVideoSink>
#include <QVariant>
#include <QMutexLocker>
#include <QMutex>
#include "qtquickrenderer.h"

class CuteRenderer : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QObject* videoSink READ getVideoSink WRITE setVideoSink NOTIFY videoSinkChanged FINAL)
public:
    explicit CuteRenderer(QObject *parent = nullptr);
    ~CuteRenderer();

    void startWorker();

    Q_INVOKABLE void renderFrames(int frames);
    Q_INVOKABLE void setResolution(const QSize size);
    Q_INVOKABLE void setFps(int fps);

    Q_INVOKABLE void setVideoSink(QObject *videosink);
    QObject *getVideoSink() const;

    QImage getFrame(int frame);

    Q_INVOKABLE bool setItemProperty(const QString name, const QVariant &value);
    Q_INVOKABLE QVariant itemProperty(const QString name);

signals:
    void requestRenderFrames(int frames);
    void frameRendered();
    void videoSinkChanged();

private slots:
    void requestedFrameRendered();

private:
    QThread m_thread;
    QMutex m_mutex;
    QSize m_size;
    QtQuickRenderer *m_renderer = nullptr;
    QVideoFrameFormat *m_vff = nullptr;
    QVideoSink *m_videosink=nullptr;
    int m_fps=30;

};

#endif // RENDERTHREAD_H
