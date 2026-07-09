#ifndef SENSOR_H
#define SENSOR_H

#include <QString>

// Represents a single network-accessible sensor endpoint.
struct Sensor
{
    QString name;
    QString ip;
    int port;
    //check
};

#endif // SENSOR_H
