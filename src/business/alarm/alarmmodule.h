//警告信息
#ifndef ALARMMODULE_H
#define ALARMMODULE_H

#include <QObject>

class AlarmModule : public QObject
{
    Q_OBJECT
public:
    explicit AlarmModule(QObject *parent = nullptr);

signals:
};

#endif // ALARMMODULE_H
