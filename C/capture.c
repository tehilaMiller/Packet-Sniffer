#include <stdio.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <linux/if_ether.h>
#include "capture.h"

int capture_open(void)
{
    int sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sockfd < 0) {
        perror("socket");
    }
    return sockfd;
}
ssize_t capture_next_packet(int sockfd, unsigned char *buffer, size_t buffer_size)
{
    ssize_t data_size = recvfrom(sockfd, buffer, buffer_size, 0, NULL, NULL);
    if (data_size < 0) {
        perror("recvfrom");
    }
    return data_size;
}