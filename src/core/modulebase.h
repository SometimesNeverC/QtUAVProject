#ifndef MODULEBASE_H
#define MODULEBASE_H

#include <QWidget>

class modulebase : public QWidget
{
    Q_OBJECT

public:
    explicit modulebase(QWidget *parent = nullptr);
    ~modulebase() override;
};
#endif // MODULEBASE_H
