#ifndef ZEROMQBACKEND_H
#define ZEROMQBACKEND_H

#include <QObject>

class ZeromqBackend : public QObject
{
    Q_OBJECT
public:
    explicit ZeromqBackend(QObject *parent = nullptr);

signals:
};

#endif // ZEROMQBACKEND_H
