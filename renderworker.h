#ifndef RENDERWORKER_H
#define RENDERWORKER_H

#include <QObject>

class RenderWorker : public QObject
{
    Q_OBJECT
public:
    explicit RenderWorker(QObject *parent = nullptr);

    int frames() const;

signals:

public slots:

};

#endif // RENDERWORKER_H
