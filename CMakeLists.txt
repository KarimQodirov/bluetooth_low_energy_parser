cmake_minimum_required(VERSION 3.10)
project(ble_parser C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(ble_core STATIC
    src/ble_parser.c
)
target_include_directories(ble_core PUBLIC
    include
)

add_library(ble_inspector STATIC
    tools/inspector/ble_inspector.c
)
target_include_directories(ble_inspector PUBLIC
    tools/inspector
    include
)

add_executable(ble_example
    examples/main.c
)
target_link_libraries(ble_example PRIVATE
    ble_core
    ble_inspector
)