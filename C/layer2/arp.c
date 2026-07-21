#include <stdio.h>
#include <arpa/inet.h>
#include "layer2/arp.h"

static void print_mac(const uint8_t mac[6])
{
    printf("%02x:%02x:%02x:%02x:%02x:%02x",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

static void print_ip(const uint8_t ip[4])
{
    printf("%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);
}

static const char *operation_name(uint16_t op)
{
    switch (op) {
        case 1: return "Request";
        case 2: return "Reply";
        default: return "Unknown";
    }
}

void arp_parse_and_print(const unsigned char *buffer)
{
    const struct arp_header *arp = (const struct arp_header *)buffer;
    uint16_t operation = ntohs(arp->operation);

    printf("Layer 2 (ARP)\n--------------\n");
    printf("Protocol         : ARP\n");
    printf("Hardware Type    : %u\n", ntohs(arp->hardware_type));
    printf("Protocol Type    : 0x%04x\n", ntohs(arp->protocol_type));
    printf("Operation        : %u (%s)\n", operation, operation_name(operation));
    printf("Sender MAC       : ");
    print_mac(arp->sender_mac);
    printf("\nSender IP        : ");
    print_ip(arp->sender_ip);
    printf("\nTarget MAC       : ");
    print_mac(arp->target_mac);
    printf("\nTarget IP        : ");
    print_ip(arp->target_ip);
    printf("\n\n");
}