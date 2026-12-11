#ifndef RENDERTHREAD_H
#define RENDERTHREAD_H

#include <QObject>
#include <QThread>
#include <QVideoFrameFormat>
#include <QVideoFrame>
#include <QVideoSink>

#include "qtquickrenderer.h"

class renderthread : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QObject* videoSink READ getVideoSink WRITE setVideoSink NOTIFY videoSinkChanged FINAL)
public:
    explicit renderthread(QObject *parent = nullptr);
    ~renderthread();

    void startWorker();

    Q_INVOKABLE void renderFrames(int frames);
    Q_INVOKABLE void setFps(int fps);

    Q_INVOKABLE void setVideoSink(QObject *videosink);
    QObject *getVideoSink() const;

    QImage getFrame(int frame);
signals:
    void requestRenderFrames(int frames);
    void videoSinkChanged();

private slots:
    void frameRendered();

private:
    QThread m_thread;
    QSize m_size;
    QtQuickRenderer *m_renderer = nullptr;
    QVideoFrameFormat *m_vff = nullptr;
    QVideoSink *m_videosink=nullptr;
    int m_fps=30;

};

#endif // RENDERTHREAD_H
