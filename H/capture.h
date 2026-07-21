#ifndef CAPTURE_H
#define CAPTURE_H

#include <stddef.h>

int capture_open(void);
ssize_t capture_next_packet(int sockfd, unsigned char *buffer, size_t buffer_size);

#endif