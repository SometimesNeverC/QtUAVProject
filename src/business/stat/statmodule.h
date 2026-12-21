//位置解析 (temporary)
#ifndef STATMODULE_H
#define STATMODULE_H

#include <QObject>

class StatModule : public QObject
{
    Q_OBJECT
public:
    explicit StatModule(QObject *parent = nullptr);

signals:
};

#endif // STATMODULE_H
