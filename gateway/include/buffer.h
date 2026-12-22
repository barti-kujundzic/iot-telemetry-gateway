
#ifndef BUFFER_H
#define BUFFER_H

#include <pthread.h>
#include <stdbool.h>

#include "sensor.h"

#define BUFFER_CAPACITY 10

typedef struct
{
    SensorData data[BUFFER_CAPACITY];

    int head;
    int tail;
    int count;

    bool closed;

    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;

} CircularBuffer;

int buffer_init(CircularBuffer *buffer);

int buffer_push(CircularBuffer *buffer, const SensorData *data);

int buffer_pop(CircularBuffer *buffer, SensorData *data);

void buffer_close(CircularBuffer *buffer);

void buffer_destroy(CircularBuffer *buffer);

#endif
