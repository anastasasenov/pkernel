/** pkernel : kernel-impl */

#include "kernel.h"
#include "task.h"
#include "timer.h"

void kernel_init(void) {

    hal_init();
    timer_subsystem_init();
    scheduler_init();
}

void kernel_start(void) {

    /** simple loop */
    for (;;) {

        scheduler_step();
        hal_idle();
    }

    /** Execute one round-robin scheduling pass with optimization
    for (;;) {

        bool ran_task = scheduler_step();
        if (!ran_task) {
            hal_idle();
        }
    }
    */
}

void kernel_print(
    const char *str) {

    if (str == NULL) {
        return;
    }
    while (*str != '\0') {
        hal_console_putc(*str++);
    }
}
