#ifndef ETHERNET_H
#define ETHERNET_H

#include <stdint.h>

#define ETHERNET_HEADER_LEN 14

struct eth_header {
    uint8_t dst_mac[6];
    uint8_t src_mac[6];
    uint16_t ether_type;
} __attribute__((packed));

uint16_t ethernet_parse_and_print(const unsigned char *buffer);

#endif 