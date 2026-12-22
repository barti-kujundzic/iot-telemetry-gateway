
#include "network.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int network_connect(const char *host, int port)
{
    int socket_fd;
    struct sockaddr_in server_address;

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (socket_fd < 0)
    {
        perror("socket");
        return -1;
    }

    memset(&server_address, 0, sizeof(server_address));

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons((unsigned short)port);

    if (inet_pton(AF_INET, host, &server_address.sin_addr) <= 0)
    {
        perror("inet_pton");
        close(socket_fd);
        return -1;
    }

    if (connect(socket_fd,
                (struct sockaddr *)&server_address,
                sizeof(server_address)) < 0)
    {
        perror("connect");
        close(socket_fd);
        return -1;
    }

    printf("[NETWORK] Connected to %s:%d\n", host, port);

    return socket_fd;
}

int network_send(int socket_fd, const SensorData *data)
{
    char message[256];

    int length = snprintf(
        message,
        sizeof(message),
        "{\"sensor_id\":%d,\"temperature\":%.2f,\"humidity\":%.2f}\n",
        data->id,
        data->temperature,
        data->humidity);

    if (length < 0 || (size_t)length >= sizeof(message))
    {
        fprintf(stderr, "[NETWORK] Message formatting failed\n");
        return -1;
    }

    size_t total_sent = 0;

    while (total_sent < (size_t)length)
    {
        ssize_t bytes_sent = send(
            socket_fd,
            message + total_sent,
            (size_t)length - total_sent,
            MSG_NOSIGNAL);

        if (bytes_sent < 0)
        {
            perror("send");
            return -1;
        }

        if (bytes_sent == 0)
        {
            fprintf(stderr, "[NETWORK] Connection closed while sending\n");
            return -1;
        }

        total_sent += (size_t)bytes_sent;
    }

    return 0;
}

void network_disconnect(int socket_fd)
{
    if (socket_fd >= 0)
    {
        close(socket_fd);
        printf("[NETWORK] Disconnected\n");
    }
}
