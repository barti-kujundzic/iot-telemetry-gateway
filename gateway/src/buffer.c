
#include "buffer.h"
#include <errno.h>

int buffer_init(CircularBuffer *buffer)
{
    buffer->head = 0;
    buffer->tail = 0;
    buffer->count = 0;
    buffer->closed = false;

    int result = pthread_mutex_init(&buffer->mutex, NULL);
    if (result != 0)
        return result;

    result = pthread_cond_init(&buffer->not_empty, NULL);
    if (result != 0)
    {
        pthread_mutex_destroy(&buffer->mutex);
        return result;
    }

    result = pthread_cond_init(&buffer->not_full, NULL);
    if (result != 0)
    {
        pthread_cond_destroy(&buffer->not_empty);
        pthread_mutex_destroy(&buffer->mutex);
        return result;
    }

    return 0;
}

int buffer_push(CircularBuffer *buffer, const SensorData *data)
{
    pthread_mutex_lock(&buffer->mutex);

    while (buffer->count == BUFFER_CAPACITY && !buffer->closed)
    {
        pthread_cond_wait(&buffer->not_full, &buffer->mutex);
    }

    if (buffer->closed)
    {
        pthread_mutex_unlock(&buffer->mutex);
        return ECANCELED;
    }

    buffer->data[buffer->head] = *data;
    buffer->head = (buffer->head + 1) % BUFFER_CAPACITY;
    buffer->count++;

    pthread_cond_signal(&buffer->not_empty);
    pthread_mutex_unlock(&buffer->mutex);

    return 0;
}

int buffer_pop(CircularBuffer *buffer, SensorData *data)
{
    pthread_mutex_lock(&buffer->mutex);

    while (buffer->count == 0 && !buffer->closed)
    {
        pthread_cond_wait(&buffer->not_empty, &buffer->mutex);
    }

    if (buffer->count == 0 && buffer->closed)
    {
        pthread_mutex_unlock(&buffer->mutex);
        return ECANCELED;
    }

    *data = buffer->data[buffer->tail];
    buffer->tail = (buffer->tail + 1) % BUFFER_CAPACITY;
    buffer->count--;

    pthread_cond_signal(&buffer->not_full);
    pthread_mutex_unlock(&buffer->mutex);

    return 0;
}

void buffer_close(CircularBuffer *buffer)
{
    pthread_mutex_lock(&buffer->mutex);

    buffer->closed = true;

    pthread_cond_broadcast(&buffer->not_empty);
    pthread_cond_broadcast(&buffer->not_full);

    pthread_mutex_unlock(&buffer->mutex);
}

void buffer_destroy(CircularBuffer *buffer)
{
    pthread_cond_destroy(&buffer->not_empty);
    pthread_cond_destroy(&buffer->not_full);
    pthread_mutex_destroy(&buffer->mutex);
}
