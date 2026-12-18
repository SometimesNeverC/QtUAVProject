#ifndef HTTPSERVER_H
#define HTTPSERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QFile>
#include <QDebug>

class HttpServer : public QTcpServer
{
    Q_OBJECT
public:
    explicit HttpServer(QObject *parent = nullptr);
    bool startServer(quint16 port = 8888);
    QString getUrl() const { return QString("http://127.0.0.1:%1/").arg(m_port); }

protected:
    void incomingConnection(qintptr socketDescriptor) override;
private slots:
    void onReadyRead();
    void onDisconnected();
private:
    void handleRequest(QTcpSocket *sock, const QByteArray &req);
    QByteArray mimeBySuffix(const QString &path);
    quint16 m_port{0};

};

#endif // HTTPSERVER_H
