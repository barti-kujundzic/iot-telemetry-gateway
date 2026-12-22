
#include "network.h"

#include <stdio.h>

int main(void)
{
    SensorData sensor;

    sensor.id = 1;
    sensor.temperature = 24.5f;
    sensor.humidity = 55.2f;

    int socket_fd = network_connect("127.0.0.1", 9000);

    if (socket_fd < 0)
    {
        fprintf(stderr, "Failed to connect to server\n");
        return 1;
    }

    if (network_send(socket_fd, &sensor) != 0)
    {
        fprintf(stderr, "Failed to send sensor data\n");
        network_disconnect(socket_fd);
        return 1;
    }

    printf("[TEST] Sensor data sent successfully\n");

    network_disconnect(socket_fd);

    return 0;
}
