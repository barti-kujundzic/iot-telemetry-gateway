
#ifndef SENSOR_H
#define SENSOR_H

typedef struct {
    int id;
    float temperature;
    float humidity;
} SensorData;

void sensor_initialize(SensorData *sensor, int id);
void sensor_read(SensorData *sensor);

#endif
