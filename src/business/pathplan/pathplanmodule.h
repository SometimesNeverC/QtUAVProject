//路径优化
#ifndef PATHPLANMODULE_H
#define PATHPLANMODULE_H

#include <QObject>

class PathplanModule : public QObject
{
    Q_OBJECT
public:
    explicit PathplanModule(QObject *parent = nullptr);

signals:
};

#endif // PATHPLANMODULE_H
