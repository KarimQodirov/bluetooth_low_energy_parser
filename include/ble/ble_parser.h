#ifndef BLE_PARSER_H
#define BLE_PARSER_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "ble_frame.h"

// Calculate BLE 24-bit CRC (Polynomial: 0x00065B)
uint32_t calculate_ble_crc(const uint8_t *data, size_t len);

// Parse raw byte stream into BLE frame structure
bool parse_ble_frame(const uint8_t *raw_buf, size_t buf_len, ble_frame_t *frame);

#endif // BLE_PARSER_H