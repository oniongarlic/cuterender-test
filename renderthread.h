#ifndef RENDERTHREAD_H
#define RENDERTHREAD_H

#include <QObject>
#include <QThread>

#include "qtquickrenderer.h"

class renderthread : public QObject
{
    Q_OBJECT
public:
    explicit renderthread(QObject *parent = nullptr);
    ~renderthread();

    void startWorker();

    Q_INVOKABLE void renderFrames(int frames);
    Q_INVOKABLE void setFps(int fps);

    QImage getFrame(int frame);
signals:
    void requestRenderFrames(int frames);

private:
    QThread m_thread;
    QtQuickRenderer *m_renderer = nullptr;
    int m_fps=30;

};

#endif // RENDERTHREAD_H
