
#ifndef NETWORK_H
#define NETWORK_H

#include "sensor.h"

int network_connect(const char *host, int port);
int network_send(int socket_fd, const SensorData *data);
void network_disconnect(int socket_fd);

#endif
