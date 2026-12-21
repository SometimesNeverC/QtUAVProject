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
    //先得到请求方法(判断是不是GET)
    QByteArray line = req.split('\n')[0];
    if (!line.startsWith("GET "))
    {
        sock->write("HTTP/1.1 405 Method Not Allowed\r\nContent-Length:0\r\n\r\n");
        sock->flush();
        sock->close();
        return;
    }

    // 先去掉查询参数，例如 /app.js?ts=123
    // 然后得到路径信息，将请求的路径信息进行下一步封装
    QString rawPath = QString::fromUtf8(line.split(' ')[1]);
    QString path = rawPath.section('?', 0, 0);
    path = QUrl::fromPercentEncoding(path.toUtf8());

    // 首页映射到 qrc:/html/index.html
    if (path == "/" || path.isEmpty())
        path = "/html/index.html";

    // 浏览器请求 /app.js 和 /qwebchannel.js 时，实际资源在 qrc:/html/app.js qrc:/html/qwebcannel.js
    if (!path.startsWith("/html/"))
        path = "/html" + path;

    // 防止通过 ../ 读取 qrc 之外的资源
    if (path.contains(".."))
    {
        sock->write("HTTP/1.1 403 Forbidden\r\nContent-Length:0\r\n\r\n");
        sock->flush();
        sock->close();
        return;
    }

    if(path == "/favicon.ico")
    {
        sock->write("HTTP/1.1 204 No Content\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
        sock->flush();
        sock->close();
        return;
    }

    // 从 qrc 读取资源
    QString resPath = ":" + path;
    QFile f(resPath);
    if (!f.open(QIODevice::ReadOnly))
    {
        qWarning() << "HTTP resource not found:" << path
                   << "qrc path:" << resPath;

        QByteArray notFound = "404 Not Found: " + path.toUtf8();
        QByteArray resp;
        resp += "HTTP/1.1 404 Not Found\r\n";
        resp += "Content-Type: text/plain; charset=utf-8\r\n";
        resp += "Content-Length: " + QByteArray::number(notFound.size()) + "\r\n";
        resp += "Connection: close\r\n\r\n";
        resp += notFound;

        sock->write(resp);
        sock->flush();
        sock->close();
        return;
    }

    QByteArray body = f.readAll();
    f.close();

    QString mime = mimeBySuffix(path);

    QByteArray resp;
    resp += QString("HTTP/1.1 200 OK\r\nContent-Type: %1\r\nContent-Length: %2\r\nConnection: close\r\n\r\n")
                .arg(mime)
                .arg(body.size())
                .toUtf8();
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
