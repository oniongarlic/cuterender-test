#ifndef RENDEREDFRAMEIMAGEPROVIDER_H
#define RENDEREDFRAMEIMAGEPROVIDER_H

#include <QObject>
#include <QQuickImageProvider>

#include "renderthread.h"

class RenderedFrameImageProvider : public QQuickImageProvider
{
public:
    explicit RenderedFrameImageProvider(renderthread *rt);

    QImage requestImage(const QString &id, QSize *size, const QSize &requestedSize) override;
private:
    renderthread *m_rt = nullptr;
};

#endif // RENDEREDFRAMEIMAGEPROVIDER_H
