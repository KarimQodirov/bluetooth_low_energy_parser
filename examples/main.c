#include <stdio.h>
#include <string.h>
#include "ble_frame.h"
#include "ble_parser.h"
#include "ble_inspector.h"

int main(void) {
    // --- Sample 1: ADV_IND (Connectable undirected advertising with Local Name) ---
    uint8_t packet_1[] = {
        0xD6, 0xBE, 0x89, 0x8E, // Access Address (BLE Advertising default)
        0x40, 0x0B,             // Header: PDU Type = 0 (ADV_IND), Length = 11 (6 bytes AdvA + 5 bytes payload)
        0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, // AdvA (MAC: BC:9A:78:56:34:12)
        // AD Structure: Length=4, Type=0x09 (Complete Local Name), Data="ESP32"
        0x04, 0x09, 'E', 'S', 'P', 
        0xAA, 0xBB, 0xCC        // CRC Placeholder (3 bytes)
    };

    // --- Sample 2: ADV_NONCONN_IND (Beacon / Non-connectable packet) ---
    uint8_t packet_2[] = {
        0xD6, 0xBE, 0x89, 0x8E, 
        0x42, 0x09,             // Header: PDU Type = 2 (ADV_NONCONN_IND), Length = 9
        0x11, 0x22, 0x33, 0x44, 0x55, 0x66, // AdvA
        0x02, 0x01, 0x06,       // AD Structure: Flags (LE General Discoverable)
        0x11, 0x22, 0x33        // CRC Placeholder
    };

    int choice = 0;
    printf("=================================================\n");
    printf("        BLE (BLUETOOTH LOW ENERGY) PARSER        \n");
    printf("=================================================\n");
    printf("Select BLE packet to inspect:\n");
    printf("  1. ADV_IND (Connectable Device with Name 'ESP32')\n");
    printf("  2. ADV_NONCONN_IND (Non-connectable Beacon packet)\n");
    printf("Enter choice (1-2): ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid input!\n");
        return 1;
    }

    uint8_t *selected_packet = NULL;
    size_t packet_len = 0;

    switch (choice) {
        case 1:
            selected_packet = packet_1;
            packet_len = sizeof(packet_1);
            break;
        case 2:
            selected_packet = packet_2;
            packet_len = sizeof(packet_2);
            break;
        default:
            printf("Unknown option.\n");
            return 1;
    }

    // Auto-inject CRC into the last 3 bytes
    uint32_t crc = calculate_ble_crc(selected_packet, packet_len - 3);
    selected_packet[packet_len - 3] = crc & 0xFF;
    selected_packet[packet_len - 2] = (crc >> 8) & 0xFF;
    selected_packet[packet_len - 1] = (crc >> 16) & 0xFF;

    ble_frame_t frame;
    memset(&frame, 0, sizeof(frame));

    if (parse_ble_frame(selected_packet, packet_len, &frame)) {
        print_ble_frame_info(&frame);
    } else {
        printf("\n[ERROR] Failed to parse BLE packet.\n");
    }

    return 0;
}