#ifndef ARP_H
#define ARP_H

#include <stdint.h>


struct arp_header {
    uint16_t hardware_type;      
    uint16_t protocol_type;     
    uint8_t  hardware_addr_len;  
    uint8_t  protocol_addr_len;  
    uint16_t operation;         
    uint8_t  sender_mac[6];
    uint8_t  sender_ip[4];
    uint8_t  target_mac[6];
    uint8_t  target_ip[4];
} __attribute__((packed));

void arp_parse_and_print(const unsigned char *buffer);

#endif