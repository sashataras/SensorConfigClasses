#include "sensorconfigmanager.h"
#include <QFile>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

SensorConfigManager::SensorConfigManager(const QString& filePath)
    : m_filePath(filePath)
{}

//sensor objects -> json file
bool SensorConfigManager::saveSensors(const QVector<Sensor>& sensors)
{
    QFile file(m_filePath);

    if (!file.open(QIODevice::WriteOnly))
    {
        return false;
    }


    QJsonArray sensorArray;

    for (const Sensor& sensor : sensors)
    {
        QJsonObject sensorObj;
        sensorObj["name"] = sensor.name;
        sensorObj["ip"]   = sensor.ip;
        sensorObj["port"] = sensor.port;

        sensorArray.append(sensorObj);
    }

    QJsonObject root;
    root["sensors"] = sensorArray;//(sensorArray);
    QJsonDocument doc(root);

    file.write(doc.toJson());
    file.close();

    return true;
}

//json file -> sensor objects
bool SensorConfigManager::loadSensors(QVector<Sensor>& sensors)
{
    QFile file(m_filePath);
    if (!file.open(QIODevice::ReadOnly))
    {
        return false;
    }

    QByteArray fileData = file.readAll();
    file.close();

    //QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(fileData); //&parseError
    QJsonObject root = jsonDoc.object();
    QJsonArray sensorArray = root["sensors"].toArray();

    sensors.clear(); // in case there are things in there already
    //we put stuff in the vector

    for (int i = 0; i < sensorArray.size(); ++i)
    {
        QJsonObject sensorObj = sensorArray[i].toObject();
        Sensor sensor;
        sensor.name = sensorObj["name"].toString();
        sensor.ip = sensorObj["ip"].toString();
        sensor.port = sensorObj["port"].toInt();

        sensors.append(sensor);
    }
    return true;
}
