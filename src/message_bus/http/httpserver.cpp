#include "httpserver.h"

HttpServer::HttpServer(QObject *parent)
    : QTcpServer{parent}
{}

bool HttpServer::startServer(quint16 port)
{
    if (!listen(QHostAddress::LocalHost, port))
    {
        qCritical() << "HTTP server listen failed, port:" << port
                    << " reason:" << errorString();
        return false;
    }
    m_port = serverPort();
    qDebug() << "local map static server running at:" << getUrl();
    return true;
}

void HttpServer::incomingConnection(qintptr socketDescriptor)
{
    QTcpSocket *socket = new QTcpSocket(this);
    socket->setSocketDescriptor(socketDescriptor);
    connect(socket, &QTcpSocket::readyRead, this, &HttpServer::onReadyRead);
    connect(socket, &QTcpSocket::disconnected, this, &HttpServer::onDisconnected);

}

void HttpServer::onReadyRead()
{
    QTcpSocket *sock = dynamic_cast<QTcpSocket *>(sender());
    if(!sock) return;
    QByteArray buf = sock->readAll();
    handleRequest(sock, buf);
}

void HttpServer::onDisconnected()
{
    sender()->deleteLater();
}

void HttpServer::handleRequest(QTcpSocket *sock, const QByteArray &req)
{
    QByteArray line = req.split('\n')[0];
    if (!line.startsWith("GET "))
    {
        sock->write("HTTP/1.1 405 Method Not Allowed\r\nContent-Length:0\r\n\r\n");
        sock->flush();
        sock->close();
        return;
    }
    QString path = line.split(' ')[1];
    if (path == "/" || path.isEmpty())
        path = "/html/index.html";

    // 从 qrc 读取资源（沿用你原来的 htmlResource.qrc）
    QString resPath = ":" + path;
    QFile f(resPath);
    if (!f.open(QIODevice::ReadOnly))
    {
        sock->write("HTTP/1.1 404 Not Found\r\nContent-Length:0\r\n\r\n");
        sock->flush();
        sock->close();
        return;
    }
    QByteArray body = f.readAll();
    QString mime = mimeBySuffix(path);

    QByteArray resp;
    resp += QString("HTTP/1.1 200 OK\r\nContent-Type: %1\r\nContent-Length: %2\r\n\r\n")
                .arg(mime).arg(body.size()).toUtf8();
    resp += body;
    sock->write(resp);
    sock->flush();
    sock->close();
}

QByteArray HttpServer::mimeBySuffix(const QString &name)
{
    if (name.endsWith(".html")) return "text/html;charset=utf-8";
    if (name.endsWith(".js")) return "application/javascript;charset=utf-8";
    if (name.endsWith(".css")) return "text/css;charset=utf-8";
    return "application/octet-stream";
}
