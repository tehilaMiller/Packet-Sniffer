#ifndef VLAN_H
#define VLAN_H

#include <stdint.h>

#define VLAN_TAG_LEN 4

struct vlan_tag {
    uint16_t tci;
    uint16_t ether_type; 
} __attribute__((packed));

uint16_t vlan_parse_and_print(const unsigned char *buffer);

#endif