#ifndef BLE_FRAME_H
#define BLE_FRAME_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

// BLE Advertising Packet Types (PDU Types)
#define BLE_ADV_IND          0x00
#define BLE_ADV_DIRECT_IND   0x01
#define BLE_ADV_NONCONN_IND  0x02
#define BLE_SCAN_REQ         0x03
#define BLE_SCAN_RSP         0x04
#define BLE_CONNECT_REQ      0x05
#define BLE_ADV_SCAN_IND     0x06

// 1. BLE Advertising Header (2 bytes)
typedef struct {
    uint8_t adv_type   : 4;  // PDU Type
    uint8_t rfru1      : 2;  // Reserved for future use
    uint8_t tx_add     : 1;  // Transmitter address type (0=Public, 1=Random)
    uint8_t rx_add     : 1;  // Receiver address type (0=Public, 1=Random)
    uint8_t length     : 8;  // Payload length (Payload + 6 bytes of AdvA)
} __attribute__((packed)) ble_adv_header_t;

// 2. BLE Link Layer Frame Structure
typedef struct {
    uint32_t           access_address; // Access Address (33889fprintf or advertising 0x8E89BED6)
    ble_adv_header_t   header;
    uint8_t            adv_a[6];       // Advertiser Address (MAC)
    uint8_t            payload[31];    // Advertising Data (AD structures)
    size_t             payload_len;
    uint32_t           crc;            // 3-byte CRC
    bool               is_valid;
} ble_frame_t;

#endif // BLE_FRAME_H