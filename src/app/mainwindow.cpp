#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    resize(1800, 950);
    setMinimumSize(600, 450);

    if(m_server.startServer(8888))
    {
        m_widget = new QWidget(this);
        setCentralWidget(m_widget);

        mainLayout = new QVBoxLayout(m_widget);
        mainLayout->setContentsMargins(0,0,0,0);

        m_show = new MapWidget(m_widget, &m_server, &m_mapApi, &m_geo);
        mainLayout->addWidget(m_show);
    }
}

MainWindow::~MainWindow() = default;
