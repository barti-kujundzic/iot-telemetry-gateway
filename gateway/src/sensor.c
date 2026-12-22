
#include "sensor.h"

#include <stdlib.h>

void sensor_initialize(SensorData *sensor, int id)
{
    sensor->id = id;
    sensor->temperature = 0.0f;
    sensor->humidity = 0.0f;
}

void sensor_read(SensorData *sensor)
{
    sensor->temperature = 20.0f + (float)(rand() % 150) / 10.0f;
    sensor->humidity = 30.0f + (float)(rand() % 500) / 10.0f;
}
