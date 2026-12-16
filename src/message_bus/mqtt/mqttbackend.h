#ifndef MQTTBACKEND_H
#define MQTTBACKEND_H

#include <QObject>

class MqttBackend : public QObject
{
    Q_OBJECT
public:
    explicit MqttBackend(QObject *parent = nullptr);

signals:
};

#endif // MQTTBACKEND_H
