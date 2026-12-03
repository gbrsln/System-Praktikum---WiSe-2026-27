#ifndef LINEBUFFER_H
#define lINEBUFFER_H

#include <stddef.h>

int readLine(int socket_fd, char *buffer, size_t size);

#endif