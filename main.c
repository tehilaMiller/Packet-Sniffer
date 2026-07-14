#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <linux/if_ether.h>   
#include <linux/if_packet.h>  

#define BUFFER_SIZE 65536

int main(void)
{
    int sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    unsigned char buffer[BUFFER_SIZE];
    unsigned long packet_count = 0;

    while (1) {
        ssize_t data_size = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, NULL, NULL);
        if (data_size < 0) {
            perror("recvfrom");
            break;
        }

        packet_count++;
        printf("Packet #%lu | גודל: %zd bytes\n", packet_count, data_size);
    }

    close(sockfd);
    return EXIT_SUCCESS;
}