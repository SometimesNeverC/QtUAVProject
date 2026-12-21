// 流程：
// 1. Chromium 内核解析 `http://127.0.0.1:8888/`
// 2. 发起 TCP 连接，连到我们自己写的 `SimpleHttpServer`（QTcpServer）
// 3. 我们的简易服务收到 GET 请求，从 qrc 资源读出 `html/index.html`
// 4. 把 html 文本 + 响应头返回给浏览器内核
// 5. Chromium 拿到 html 之后，解析里面的标签、`<script>`（百度地图 JS、qwebchannel.js）
// 6. 继续自动发起后续请求：加载地图 JS、瓦片资源，渲染地图

#ifndef HTTPSERVER_H
#define HTTPSERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QFile>
#include <QDebug>
#include <QUrl>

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
