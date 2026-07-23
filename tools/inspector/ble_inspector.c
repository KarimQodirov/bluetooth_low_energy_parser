#include "ble_inspector.h"
#include <stdio.h>

void print_ble_frame_info(const ble_frame_t *frame) {
    printf("========================================================================\n");
    printf("                 BLUETOOTH LOW ENERGY (BLE) PACKET INSPECTOR             \n");
    printf("========================================================================\n");
    
    printf("[Link Layer - Header Details]\n");
    printf("  - Access Address          : 0x%08X\n", frame->access_address);
    printf("  - PDU Type (Adv Type)     : %u ", frame->header.adv_type);
    switch (frame->header.adv_type) {
        case 0: printf("(ADV_IND - Connectable undirected)\n"); break;
        case 1: printf("(ADV_DIRECT_IND - Connectable directed)\n"); break;
        case 2: printf("(ADV_NONCONN_IND - Non-connectable undirected)\n"); break;
        case 3: printf("(SCAN_REQ - Scan request)\n"); break;
        case 4: printf("(SCAN_RSP - Scan response)\n"); break;
        case 5: printf("(CONNECT_REQ - Connection request)\n"); break;
        case 6: printf("(ADV_SCAN_IND - Scannable undirected)\n"); break;
        default: printf("(Reserved/Unknown)\n"); break;
    }
    printf("  - TxAdd (Address Type)    : %s\n", frame->header.tx_add ? "Random" : "Public");
    printf("  - RxAdd (Address Type)    : %s\n", frame->header.rx_add ? "Random" : "Public");
    printf("  - Length Field            : %u bytes\n", frame->header.length);

    printf("\n[Advertising Address (AdvA)]\n");
    printf("  - MAC Address             : %02X:%02X:%02X:%02X:%02X:%02X\n",
           frame->adv_a[5], frame->adv_a[4], frame->adv_a[3], 
           frame->adv_a[2], frame->adv_a[1], frame->adv_a[0]);

    printf("\n[Advertising Data (AD Payload)]\n");
    printf("  - Payload Length          : %zu bytes\n", frame->payload_len);
    printf("  - Payload Data (HEX)      : ");
    for (size_t i = 0; i < frame->payload_len; i++) {
        printf("%02X ", frame->payload[i]);
    }
    printf("\n");

    printf("\n[Link Layer Footer - CRC Validation]\n");
    printf("  - Received CRC            : 0x%06X\n", frame->crc);
    printf("  - Integrity Status        : %s\n", frame->is_valid ? "PASSED (Verified)" : "FAILED");
    printf("========================================================================\n");
}