# Bluetooth Low Energy (BLE) Link Layer Parser & Inspector

A lightweight, modular parser written in pure **C11** for analyzing BLE advertising and link layer packets. Designed for embedded systems, network sniffers, and educational purposes.

---

## 📁 Repository Structure

```text
ble_parser/
├── include/
│   └── ble/
│       ├── ble_frame.h     # Core BLE data structures (Link Layer, Headers)
│       └── ble_parser.h    # Parser function declarations & CRC API
├── src/
│   └── ble_parser.c        # BLE advertising packet parsing logic & CRC verification
├── tools/
│   └── inspector/
│       ├── ble_inspector.h # Inspector utility interface
│       └── ble_inspector.c # Detailed console output formatter for BLE
├── examples/
│   └── main.c              # Interactive CLI with BLE sample packets
├── CMakeLists.txt          # CMake build configuration
├── Makefile                # Make build automation
└── README.md               # Project documentation
```

---

## 🚀 Getting Started

### Prerequisites
- GCC compiler supporting C11.
- `make` or `CMake`.

### Building and Running (via Make)
```bash
# Clone and enter repository
cd ble_parser

# Compile the project
make

# Run the interactive example CLI
make run

# Clean build artifacts
make clean
```

### Building via CMake
```bash
mkdir build && cd build
cmake ..
make
./ble_example
```

---

## 💡 Code Usage Example

```c
#include <stdio.h>
#include <string.h>
#include <ble/ble_frame.h>
#include <ble/ble_parser.h>
#include <ble/ble_inspector.h>

int main(void) {
    uint8_t raw_packet[] = { /* raw bytes from BLE radio */ };
    size_t len = sizeof(raw_packet);

    ble_frame_t frame;
    memset(&frame, 0, sizeof(frame));

    if (parse_ble_frame(raw_packet, len, &frame)) {
        if (frame.is_valid) {
            printf("Successfully parsed valid BLE packet!\n");
        }
    }
    return 0;
}
```