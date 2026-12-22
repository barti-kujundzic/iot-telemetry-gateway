
#include "buffer.h"

#include <assert.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>

/* Helper function */
static SensorData create_sensor_data(int id)
{
    SensorData data = {
        .id = id,
        .temperature = 20.0f + (float)id,
        .humidity = 40.0f + (float)id};

    return data;
}

/* Test 1: FIFO behavior */
static void test_fifo(void)
{
    CircularBuffer buffer;
    assert(buffer_init(&buffer) == 0);

    SensorData first = create_sensor_data(1);
    SensorData second = create_sensor_data(2);
    SensorData third = create_sensor_data(3);
    SensorData result;

    assert(buffer_push(&buffer, &first) == 0);
    assert(buffer_push(&buffer, &second) == 0);
    assert(buffer_push(&buffer, &third) == 0);

    assert(buffer_pop(&buffer, &result) == 0);
    assert(result.id == 1);

    assert(buffer_pop(&buffer, &result) == 0);
    assert(result.id == 2);

    assert(buffer_pop(&buffer, &result) == 0);
    assert(result.id == 3);

    buffer_close(&buffer);
    buffer_destroy(&buffer);

    printf("[PASS] FIFO test\n");
}

/* Test 2: Circular buffer wraparound */
static void test_wraparound(void)
{
    CircularBuffer buffer;
    assert(buffer_init(&buffer) == 0);

    SensorData data;
    SensorData result;

    for (int i = 1; i <= BUFFER_CAPACITY; i++)
    {
        data = create_sensor_data(i);
        assert(buffer_push(&buffer, &data) == 0);
    }

    for (int i = 1; i <= 5; i++)
    {
        assert(buffer_pop(&buffer, &result) == 0);
        assert(result.id == i);
    }

    for (int i = BUFFER_CAPACITY + 1;
         i <= BUFFER_CAPACITY + 5; i++)
    {
        data = create_sensor_data(i);
        assert(buffer_push(&buffer, &data) == 0);
    }

    for (int i = 6; i <= BUFFER_CAPACITY + 5; i++)
    {
        assert(buffer_pop(&buffer, &result) == 0);
        assert(result.id == i);
    }

    buffer_close(&buffer);
    buffer_destroy(&buffer);

    printf("[PASS] Circular wraparound test\n");
}

/* Test 3: Consumer waits when buffer is empty */
static void *waiting_consumer(void *arg)
{
    CircularBuffer *buffer = arg;
    SensorData result;

    int status = buffer_pop(buffer, &result);

    assert(status == 0);
    assert(result.id == 42);

    return NULL;
}

static void test_empty_buffer_wait(void)
{
    CircularBuffer buffer;
    assert(buffer_init(&buffer) == 0);

    pthread_t consumer;

    assert(pthread_create(
               &consumer, NULL, waiting_consumer, &buffer) == 0);

    sleep(1);

    SensorData data = create_sensor_data(42);
    assert(buffer_push(&buffer, &data) == 0);

    assert(pthread_join(consumer, NULL) == 0);

    buffer_close(&buffer);
    buffer_destroy(&buffer);

    printf("[PASS] Empty buffer wait test\n");
}

/* Test 4: Producer waits when buffer is full */
typedef struct
{
    CircularBuffer *buffer;
    int status;
} ProducerTestArgs;

static void *waiting_producer(void *arg)
{
    ProducerTestArgs *args = arg;

    SensorData data = create_sensor_data(99);
    args->status = buffer_push(args->buffer, &data);

    return NULL;
}

static void test_full_buffer_wait(void)
{
    CircularBuffer buffer;
    assert(buffer_init(&buffer) == 0);

    SensorData data;
    SensorData result;

    for (int i = 1; i <= BUFFER_CAPACITY; i++)
    {
        data = create_sensor_data(i);
        assert(buffer_push(&buffer, &data) == 0);
    }

    ProducerTestArgs args = {
        .buffer = &buffer,
        .status = -1};

    pthread_t producer;

    assert(pthread_create(
               &producer, NULL, waiting_producer, &args) == 0);

    sleep(1);

    assert(buffer_pop(&buffer, &result) == 0);

    assert(pthread_join(producer, NULL) == 0);
    assert(args.status == 0);

    buffer_close(&buffer);

    int found = 0;

    while (buffer_pop(&buffer, &result) == 0)
    {
        if (result.id == 99)
        {
            found = 1;
        }
    }

    assert(found == 1);

    buffer_destroy(&buffer);

    printf("[PASS] Full buffer wait test\n");
}

/* Test 5: Closing an empty buffer wakes consumer */
static void *consumer_waiting_for_close(void *arg)
{
    CircularBuffer *buffer = arg;
    SensorData result;

    int status = buffer_pop(buffer, &result);

    assert(status == ECANCELED);

    return NULL;
}

static void test_close_empty_buffer(void)
{
    CircularBuffer buffer;
    assert(buffer_init(&buffer) == 0);

    pthread_t consumer;

    assert(pthread_create(
               &consumer, NULL, consumer_waiting_for_close, &buffer) == 0);

    sleep(1);

    buffer_close(&buffer);

    assert(pthread_join(consumer, NULL) == 0);

    buffer_destroy(&buffer);

    printf("[PASS] Close empty buffer test\n");
}

/* Test 6: Closing a full buffer wakes producer */
static void test_close_full_buffer(void)
{
    CircularBuffer buffer;
    assert(buffer_init(&buffer) == 0);

    SensorData data;

    for (int i = 1; i <= BUFFER_CAPACITY; i++)
    {
        data = create_sensor_data(i);
        assert(buffer_push(&buffer, &data) == 0);
    }

    ProducerTestArgs args = {
        .buffer = &buffer,
        .status = -1};

    pthread_t producer;

    assert(pthread_create(
               &producer, NULL, waiting_producer, &args) == 0);

    sleep(1);

    buffer_close(&buffer);

    assert(pthread_join(producer, NULL) == 0);

    assert(args.status == ECANCELED);

    buffer_destroy(&buffer);

    printf("[PASS] Close full buffer test\n");
}

/* Main test runner */
int main(void)
{
    printf("Running Circular Buffer tests...\n\n");

    test_fifo();
    test_wraparound();
    test_empty_buffer_wait();
    test_full_buffer_wait();
    test_close_empty_buffer();
    test_close_full_buffer();

    printf("\nAll tests passed!\n");

    return 0;
}
