
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#include "sensor.h"
#include "collector.h"
#include "buffer.h"

#define SENSOR_COUNT 5

int main(void)
{
    CircularBuffer buffer;

    if (buffer_init(&buffer) != 0)
    {
        fprintf(stderr, "Failed to initialize buffer\n");
        return EXIT_FAILURE;
    }

    pthread_t producer_threads[SENSOR_COUNT];
    pthread_t consumer;

    CollectorArgs args[SENSOR_COUNT];

    printf("====================================\n");
    printf("      IoT TELEMETRY GATEWAY\n");
    printf("====================================\n");

    int result = pthread_create(
        &consumer,
        NULL,
        consumer_thread,
        &buffer);

    if (result != 0)
    {
        fprintf(stderr, "Failed to create consumer thread\n");
        buffer_destroy(&buffer);
        return EXIT_FAILURE;
    }

    int created = 0;

    for (int i = 0; i < SENSOR_COUNT; i++)
    {
        sensor_initialize(&args[i].sensor, i + 1);

        args[i].buffer = &buffer;
        args[i].random_seed = (unsigned int)(i + 1) * 12345U;

        result = pthread_create(
            &producer_threads[i],
            NULL,
            sensor_thread,
            &args[i]);

        if (result != 0)
        {
            fprintf(stderr, "Failed to create producer thread %d\n", i + 1);
            break;
        }

        created++;
    }

    for (int i = 0; i < created; i++)
    {
        pthread_join(producer_threads[i], NULL);
    }

    buffer_close(&buffer);

    pthread_join(consumer, NULL);

    buffer_destroy(&buffer);

    printf("\nGateway shutdown completed.\n");

    return created == SENSOR_COUNT ? EXIT_SUCCESS : EXIT_FAILURE;
}
