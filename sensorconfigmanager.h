#ifndef SENSORCONFIGMANAGER_H
#define SENSORCONFIGMANAGER_H


#include "Sensor.h"
#include <QVector>
#include <QString>

class SensorConfigManager
{
public:
    explicit SensorConfigManager(const QString& filePath);

    bool saveSensors(const QVector<Sensor>& sensors);
    bool loadSensors(QVector<Sensor>& sensors);

private:
    QString m_filePath;
};

#endif // SENSORCONFIGMANAGER_H
