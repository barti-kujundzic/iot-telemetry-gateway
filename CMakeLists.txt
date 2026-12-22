
cmake_minimum_required(VERSION 3.16)

project(IoTTelemetryGateway
    VERSION 1.0
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(Threads REQUIRED)

# Main application
add_executable(iot_gateway
    gateway/src/main.c
    gateway/src/sensor.c
    gateway/src/collector.c
    gateway/src/buffer.c
    gateway/src/network.c
)

target_include_directories(iot_gateway PRIVATE
    gateway/include
)

target_compile_options(iot_gateway PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_link_libraries(iot_gateway PRIVATE Threads::Threads)

# Testing
enable_testing()

add_executable(test_buffer
    tests/test_buffer.c
    gateway/src/buffer.c
)

target_include_directories(test_buffer PRIVATE
    gateway/include
)

target_compile_options(test_buffer PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_link_libraries(test_buffer PRIVATE Threads::Threads)

add_test(NAME BufferTests COMMAND test_buffer)

add_executable(test_network
    tests/test_network.c
    gateway/src/network.c
    gateway/src/sensor.c
)

target_include_directories(test_network PRIVATE
    gateway/include
)

target_compile_options(test_network PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)