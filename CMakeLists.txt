cmake_minimum_required(VERSION 3.16)
project(pkernel C)

# ISO C11
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(BUILD_TESTING "Build host-based unit tests for kernel modules" OFF)

add_compile_options( -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion)

set(KERNEL_SOURCES
    src/kernel.c
    src/scheduler.c
    src/ipc.c
    src/sync.c
    src/timer.c)

add_library(kernel_core STATIC ${KERNEL_SOURCES})
target_include_directories(kernel_core PUBLIC include)

if(BUILD_TESTING)
    enable_testing()

    set(TEST_SOURCES
        tests/test_main.c
        tests/test_scheduler.c
        tests/test_ipc.c
        tests/test_sync.c
        tests/test_timer.c
    )

    add_executable(kernel_tests ${TEST_SOURCES})
    target_link_libraries(kernel_tests PRIVATE kernel_core)

    if(UNIX AND NOT APPLE)
        target_link_libraries(kernel_tests PRIVATE atomic)
    endif()

    add_test(NAME MicrokernelUnitTests COMMAND kernel_tests)
else()
    # freestanding firmware build targeting QEMU x86_64 (via PVH boot)
    add_executable(kernel.elf port/qemu_hal.c)

    target_compile_options(kernel_core PRIVATE -m32 -ffreestanding -fno-builtin -fno-pie)
    target_compile_options(kernel.elf PRIVATE -m32 -ffreestanding -fno-builtin -fno-pie)

    target_link_libraries(kernel.elf PRIVATE kernel_core)
    target_link_options(kernel.elf PRIVATE 
        -m32 
        -nostdlib 
        -no-pie 
        -Wl,--build-id=none
        -Wl,-T${CMAKE_SOURCE_DIR}/linker.ld
        -Wl,-e,hal_entry
    )
endif()
