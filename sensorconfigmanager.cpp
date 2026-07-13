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

    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(fileData, &parseError);

    if (parseError.error != QJsonParseError::NoError || jsonDoc.isNull())
        return false;

    QJsonObject root = jsonDoc.object();
    QJsonArray sensorArray = root["sensors"].toArray();

    sensors.clear();
    sensors.reserve(sensorArray.size());

    for (const QJsonValue& value : sensorArray)
    {
        QJsonObject sensorObj = value.toObject();
        Sensor sensor;
        sensor.name = sensorObj["name"].toString();
        sensor.ip = sensorObj["ip"].toString();
        sensor.port = sensorObj["port"].toInt();

        sensors.append(sensor);
    }
    return true;
}
