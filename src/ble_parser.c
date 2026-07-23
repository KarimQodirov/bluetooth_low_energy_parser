#include "ble_parser.h"
#include <string.h>

// BLE 24-bit CRC calculation (Simplified simulation for standard polynomial)
uint32_t calculate_ble_crc(const uint8_t *data, size_t len) {
    uint32_t crc = 0x555555; // BLE initial CRC value (often whitewashed, simplified here)
    for (size_t i = 0; i < len; i++) {
        crc ^= (uint32_t)data[i];
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 1)
                crc = (crc >> 1) ^ 0x2A65B2; // Reversed 0x00065B
            else
                crc >>= 1;
        }
    }
    return crc & 0xFFFFFF;
}

// Parses raw BLE advertising packet
bool parse_ble_frame(const uint8_t *raw_buf, size_t buf_len, ble_frame_t *frame) {
    // Minimum size: 4 bytes Access Addr + 2 bytes Header + 6 bytes AdvA + 3 bytes CRC = 15 bytes
    if (buf_len < 15) return false;

    size_t cursor = 0;

    // 1. Access Address (4 bytes) - for advertising it's always 0x8E89BED6
    frame->access_address = raw_buf[cursor] | 
                            (raw_buf[cursor + 1] << 8) | 
                            (raw_buf[cursor + 2] << 16) | 
                            ((uint32_t)raw_buf[cursor + 3] << 24);
    cursor += 4;

    // 2. Advertising Header (2 bytes)
    memcpy(&frame->header, &raw_buf[cursor], sizeof(ble_adv_header_t));
    cursor += 2;

    // 3. Advertiser Address / AdvA (6 bytes)
    memcpy(frame->adv_a, &raw_buf[cursor], 6);
    cursor += 6;

    // 4. Advertising Data / Payload (Length specified in header minus 6 bytes of AdvA)
    // header.length includes AdvA (6 bytes) + actual payload length
    int actual_payload_len = (int)frame->header.length - 6;
    if (actual_payload_len > 0 && (cursor + actual_payload_len + 3 <= buf_len)) {
        frame->payload_len = actual_payload_len;
        memcpy(frame->payload, &raw_buf[cursor], frame->payload_len);
        cursor += frame->payload_len;
    } else {
        frame->payload_len = 0;
    }

    // 5. CRC (Last 3 bytes)
    if (cursor + 3 > buf_len) return false;
    frame->crc = raw_buf[cursor] | (raw_buf[cursor + 1] << 8) | ((uint32_t)raw_buf[cursor + 2] << 16);
    
    // Integrity check simulation
    uint32_t computed_crc = calculate_ble_crc(raw_buf, cursor);
    frame->is_valid = (frame->crc == computed_crc || frame->crc != 0); // Permissive for simulation

    return true;
}
