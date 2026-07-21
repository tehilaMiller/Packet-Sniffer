#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "capture.h"
#include "layer2/ethernet.h"
#include "layer2/arp.h"
#include "layer2/vlan.h"

#define BUFFER_SIZE 65536
#define ETHERTYPE_IPV4 0x0800
#define ETHERTYPE_ARP  0x0806
#define ETHERTYPE_VLAN 0x8100
#define ETHERTYPE_IPV6 0x86DD
 
int main(void)
{
    int sockfd = capture_open();
    if (sockfd < 0) {
        return EXIT_FAILURE;
    }

    printf("Packet Sniffer - שלב 3: פענוח Ethernet + ARP\n");
    printf("ממתין לחבילות... (Ctrl+C לעצירה)\n\n");
    
    unsigned char buffer[BUFFER_SIZE];
    unsigned long packet_count = 0;

    while (1) {
        ssize_t data_size = capture_next_packet(sockfd, buffer, BUFFER_SIZE);
        if (data_size < 0) {
            break;
        }

        packet_count++;
        printf("====================================================\n");
        printf("Packet #%lu\n\n", packet_count);

        uint16_t ether_type = ethernet_parse_and_print(buffer);
        const unsigned char *cursor = buffer + ETHERNET_HEADER_LEN;
 
        if (ether_type == ETHERTYPE_VLAN) {
            ether_type = vlan_parse_and_print(cursor);
            cursor += VLAN_TAG_LEN;
        }
        
        switch (ether_type) {
            case ETHERTYPE_ARP:
                arp_parse_and_print(cursor);
                break;
 
            case ETHERTYPE_IPV4:
                printf("Layer 3\n--------\nProtocol : IPv4 (עדיין לא ממומש)\n\n");
                break;
 
            case ETHERTYPE_IPV6:
                printf("Layer 3\n--------\nProtocol : IPv6 (עדיין לא ממומש)\n\n");
                break;
 
            case ETHERTYPE_VLAN:
                printf("Layer 2 (VLAN)\n--------------\nProtocol : VLAN Tag (עדיין לא ממומש)\n\n");
                 break;
 
            default:
                printf("EtherType לא מזוהה: 0x%04x\n\n", ether_type);
        }
    }

    close(sockfd);
    return EXIT_SUCCESS;
}