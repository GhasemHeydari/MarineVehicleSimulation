#ifndef JSON_H
#define JSON_H

#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QMap>
#include <QVariantMap>
#include <QString>
#include <QDebug>

class json
{

public:
    QJsonDocument document ;
    void writeJson(QMap<QString,QVariant>, QString);
    void appendJson(QMap<QString,QVariant>, QString);
    void writeJsonArray(QJsonArray,QString);

    QJsonDocument readJson(QString);

public:
    QJsonObject root, node;

public:    

};

#endif // ALIJSON_H
