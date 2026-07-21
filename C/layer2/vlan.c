#include <stdio.h>
#include <arpa/inet.h>
#include "layer2/vlan.h"

uint16_t vlan_parse_and_print(const unsigned char *buffer)
{
    const struct vlan_tag *vlan = (const struct vlan_tag *)buffer;

  
    uint16_t tci = ntohs(vlan->tci);

    uint8_t  pcp     = (tci >> 13) & 0x07;  
    uint8_t  dei     = (tci >> 12) & 0x01;  
    uint16_t vlan_id = tci & 0x0FFF;        
    uint16_t inner_ether_type = ntohs(vlan->ether_type);

    printf("Layer 2 (VLAN Tag - 802.1Q)\n----------------------------\n");
    printf("Protocol       : VLAN (802.1Q)\n");
    printf("PCP (Priority) : %u\n", pcp);
    printf("DEI            : %u\n", dei);
    printf("VLAN ID        : %u\n", vlan_id);
    printf("EtherType      : 0x%04x (הפרוטוקול הפנימי האמיתי)\n\n", inner_ether_type);

    return inner_ether_type;
}