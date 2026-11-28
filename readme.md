## pkernel-c11: Portable C11 Microkernel

[![License: MIT](https://shields.io)](https://opensource.org)
![AI Assisted](https://shields.io)

pkernel-c11 is a deterministic, hardware-agnostic, cooperative microkernel implemented strictly in standard ISO/IEC 9899:2011 (C11). It is designed for resource-constrained embedded systems and educational environments where portability, simplicity, and safety are paramount.


### Architectural Constraints

- Zero Assembly: No inline assembly (__asm__) or assembly source files (.s/.S) are used in the kernel core.
- Hardware Agnostic: Makes no assumptions about CPU registers, MMU/MPU, endianness, or memory-mapped I/O. Platform interactions are abstracted via a minimal Hardware Abstraction Layer (HAL).
- Stackless Execution: Context switching is achieved entirely through stackless coroutines (protothreads) using standard C switch-case Duff's device idioms, eliminating per-task stack allocations and architecture-specific stack frame manipulation.
- Lock-Free Synchronization: Inter-process communication (IPC) and synchronization primitives rely exclusively on stdatomic.h to guarantee memory ordering and thread/interrupt safety.

    
### Subsystems

1. Task Management & Stackless Coroutines (pt.h, kernel.h)

    Tasks are modeled as state machines that yield control voluntarily back to the scheduler. Because tasks share the single C runtime call stack, local variables that must persist across yields are stored inside a user-defined context structure.

    Coroutine State (lc_t): Stored as a uint16_t tracking the line number (__LINE__) of the last yield point.

    Task Control Block (tcb_t): Manages task IDs, states (TASK_READY, TASK_RUNNING, TASK_BLOCKED, TASK_TERMINATED), protothread state, and entry function pointers.

2. Round-Robin Scheduler (kernel.c)

    Operates as a deterministic, non-preemptive round-robin dispatcher over a statically allocated array of tcb_t structures (MAX_TASKS = 32). If no tasks are ready, the kernel invokes hal_idle() for low-power sleep or host yielding.

3. Synchronization & IPC (ipc.h, ipc.c)

    Atomic Binary Semaphores (k_sem_t): Thread-safe atomic counting/binary semaphores using acquire-release semantics.

    Lock-Free SPSC Message Queue (k_queue_t): Single-Producer Single-Consumer circular buffer for fixed-size messages (k_msg_t) using atomic head and tail pointers.

4. Cooperative Timers (timer.h, timer.c)

    Provides software timers integrated with protothreads via the PT_WAIT_DELAY(pt, timer, interval) macro, allowing tasks to sleep for a given number of system ticks without blocking the CPU.
    Build Instructions
    Prerequisites

### Prerequisites

* CMake 3.16 or higher

* A standard C11 compatible compiler (GCC, Clang, MSVC)

* (Optional) QEMU and an arm/riscv cross-compiler for freestanding binary targets.

### Building / Running

Building and Running Unit Tests

mkdir build && cd build
cmake -DBUILD_TESTING=ON ..
make
ctest
./kernel_tests

Building the QEMU Freestanding Binary (kernel.elf)

cmake ..
make

To run the freestanding binary in QEMU (using a suitable cross-toolchain):

qemu-system-x86_64 -kernel kernel.elf
