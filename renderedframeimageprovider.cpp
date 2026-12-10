#include "renderedframeimageprovider.h"

RenderedFrameImageProvider::RenderedFrameImageProvider(renderthread *rt)
    : QQuickImageProvider(QQuickImageProvider::Image)
{
    m_rt=rt;
}

QImage RenderedFrameImageProvider::requestImage(const QString &id, QSize *size, const QSize &requestedSize)
{
    if (!m_rt) {
        QImage tmp(requestedSize.width(), requestedSize.height(), QImage::Format_RGB32);
        return tmp;
    }

    int width = 1920;
    int height = 1080;

    if (size)
        *size = QSize(width, height);

    qDebug() << "requestImage" << id << requestedSize;

    return m_rt->getFrame(id.toInt());
}