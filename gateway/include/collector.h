
#ifndef COLLECTOR_H
#define COLLECTOR_H

#include "sensor.h"
#include "buffer.h"

typedef struct
{
    SensorData sensor;
    CircularBuffer *buffer;
    unsigned int random_seed;
} CollectorArgs;

void *sensor_thread(void *arg);

void *consumer_thread(void *arg);

#endif
