#include <stdio.h>
#include <arpa/inet.h>
#include "layer2/ethernet.h"

static void print_mac(const uint8_t mac[6])
{
    printf("%02x:%02x:%02x:%02x:%02x:%02x",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

uint16_t ethernet_parse_and_print(const unsigned char *buffer)
{
    const struct eth_header *eth = (const struct eth_header *)buffer;
    uint16_t ether_type = ntohs(eth->ether_type);

    printf("Layer 2\n--------\n");
    printf("Protocol : Ethernet II\n");
    printf("Destination MAC : ");
    print_mac(eth->dst_mac);
    printf("\nSource MAC      : ");
    print_mac(eth->src_mac);
    printf("\nEtherType       : 0x%04x\n\n", ether_type);

    return ether_type;
}