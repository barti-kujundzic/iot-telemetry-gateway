
#include "collector.h"
#include "network.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define SERVER_HOST "127.0.0.1"
#define SERVER_PORT 9000

static unsigned int next_random(unsigned int *seed)
{
    *seed = *seed * 1103515245U + 12345U;
    return (*seed / 65536U) % 32768U;
}

void *sensor_thread(void *arg)
{
    CollectorArgs *args = (CollectorArgs *)arg;

    for (int i = 0; i < 5; i++)
    {
        args->sensor.temperature =
            20.0f + (float)(next_random(&args->random_seed) % 150) / 10.0f;

        args->sensor.humidity =
            30.0f + (float)(next_random(&args->random_seed) % 500) / 10.0f;

        int result = buffer_push(args->buffer, &args->sensor);

        if (result != 0)
        {
            break;
        }

        printf("[PRODUCER] Sensor %d produced data\n",
               args->sensor.id);

        sleep(1);
    }

    return NULL;
}

void *consumer_thread(void *arg)
{
    CircularBuffer *buffer = (CircularBuffer *)arg;

    SensorData data;

    /*
     * Establish one TCP connection for the consumer.
     */
    int socket_fd = network_connect(SERVER_HOST, SERVER_PORT);

    if (socket_fd < 0)
    {
        fprintf(stderr,
                "[CONSUMER] Network unavailable. "
                "Processing data locally only.\n");
    }

    /*
     * Consume sensor data and forward it to the Python server.
     */
    while (buffer_pop(buffer, &data) == 0)
    {
        printf(
            "[CONSUMER] Sensor %d | Temperature: %.1f C | Humidity: %.1f %%\n",
            data.id,
            data.temperature,
            data.humidity);

        if (socket_fd >= 0)
        {
            if (network_send(socket_fd, &data) != 0)
            {
                fprintf(stderr,
                        "[CONSUMER] Failed to send data. "
                        "Disabling network transmission.\n");

                network_disconnect(socket_fd);
                socket_fd = -1;
            }
        }
    }

    /*
     * Close TCP connection after all data has been consumed.
     */
    if (socket_fd >= 0)
    {
        network_disconnect(socket_fd);
    }

    printf("[CONSUMER] No more data. Shutting down.\n");

    return NULL;
}
