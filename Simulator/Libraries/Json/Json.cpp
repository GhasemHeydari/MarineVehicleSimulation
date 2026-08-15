#include "Json.h"

void json::writeJson(QMap<QString, QVariant> myMap,QString filename)
{

    QJsonDocument jsondoc = QJsonDocument::fromVariant(myMap);
    QByteArray jsonData = jsondoc.toJson();

    QFile jsonF(filename);
       if (jsonF.open(QIODevice::WriteOnly)){

           jsonF.write(jsonData);
           jsonF.close();
       }
}
void json::writeJsonArray(QJsonArray jarray, QString filename){

    QJsonDocument doc(jarray);

    QFile file(filename);
    if(file.open(QIODevice::WriteOnly)){
        file.write(doc.toJson());
        file.close();
    }
}
void json::appendJson(QMap<QString, QVariant> myMap,QString filename)
{

    QJsonDocument jsondoc = QJsonDocument::fromVariant(myMap);
    QByteArray jsonData = jsondoc.toJson();

    QFile jsonF(filename);
       if (jsonF.open(QIODevice::Append)){

           jsonF.write(jsonData);
           jsonF.close();
       }
}

QJsonDocument json::readJson(QString filename)
{

    QVariantMap myMap;
    QFile jsonF(filename);
    if (jsonF.open(QIODevice::ReadOnly));
    const QByteArray jsondata = jsonF.readAll();
    const QJsonDocument jsonDoc = QJsonDocument::fromJson(jsondata);

    return jsonDoc;
}
