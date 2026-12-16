#ifndef KMLPARSER_H
#define KMLPARSER_H

#include <QObject>

class KmlParser : public QObject
{
    Q_OBJECT
public:
    explicit KmlParser(QObject *parent = nullptr);

signals:
};

#endif // KMLPARSER_H
