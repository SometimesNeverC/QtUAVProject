#include "mapwidget.h"
#include "ui_mapwidget.h"
#include <QDir>
#include <QUrl>
#include <QResource>
#include <QWebEnginePage>

MapWidget::MapWidget(QWidget *parent,
                     HttpServer *httpser,
                     MapApi *map,
                     GeofenceModule *geo)
    : QWidget(parent)
    , ui(new Ui::MapWidget),
    m_httpServer(httpser),
    m_mapProxy(map),
    m_geoService(geo)
{
    // 显式初始化名为 htmlResource 的 Qt 资源库（对应 htmlResource.qrc）。
    // AUTORCC 已自动把 qrc 编进 ui_lib 静态库，这里保留 Q_INIT_RESOURCE 是为了
    // 避免静态库中资源在某些链接顺序下未被实例化，导致 qrc:/ 路径找不到文件。
    Q_INIT_RESOURCE(htmlResource);

    ui->setupUi(this);
    if (!ui->widget)
    {
        qDebug() << "ui->widget null, check ui objectName!";
        return;
    }

    // 调试：列出编译进资源的文件，便于确认 index.html / qwebchannel.js 是否打进 qrc
    qDebug() << ":/ entryList:" << QDir(":/").entryList();
    qDebug() << ":/html entryList:" << QDir(":/html").entryList();

    m_dataStatistics = new DataStatisticsModule;
    // ---- Qt <-> 网页 JavaScript 双向通信通道 ----
    // 给当前页面设置 WebChannel，并向网页注册名为 JSInterface 的对象。
    // 注意：注册对象必须是 QObject 子类；这里把 QWebEngineView 自身暴露给 JS，
    // 网页端通过 window.JSInterface 即可调用其槽函数/读取属性。
    m_webChannel = new QWebChannel(this);
    m_webChannel->registerObject("JSInterface", m_dataStatistics);
    ui->widget->page()->setWebChannel(m_webChannel);


    // 从 Qt 资源加载页面：qrc 前缀在 .qrc 中声明为 "/html"，
    // index.html 的完整资源路径为 qrc:/html/index.html。
    QFile file(":/html/index.html");
    if(!file.exists())
        qDebug() << "找不到文件";

    //ui->widget 是 QWebEngineView，它内部封装了 Chromium 浏览器内核。
    //load 告诉内置浏览器内核，发起一次网络请求，去访问这个地址

    // 1. Chromium 内核解析 `http://127.0.0.1:8888/`
    // 2. 发起 TCP 连接，连到我们自己写的 `HttpServer`（QTcpServer）
    // 3. 我们的简易服务收到 GET 请求，从 qrc 资源读出 `html/index.html`
    // 4. 把 html 文本 + 响应头返回给浏览器内核
    // 5. Chromium 拿到 html 之后，解析里面的标签、`<script>`（百度地图 JS、qwebchannel.js）
    // 6. 继续自动发起后续请求：加载地图 JS、瓦片资源，渲染地图
    ui->widget->load(QUrl(m_httpServer->getUrl()));

    // 页面加载结果，便于在应用输出里排查地图脚本是否加载成功
    connect(ui->widget, &QWebEngineView::loadFinished, this, [](bool ok) {
        qDebug() << "页面加载完成：" << ok;
    });
}


MapWidget::~MapWidget()
{
    delete ui;
}
