#include <stdio.h>
#include "kernel.h"

void hal_init(void) {}
void hal_idle(void) {}
void hal_console_putc(char c) { (void)c; }

void run_scheduler_tests(void);
void run_ipc_tests(void);
void run_sync_tests(void);
void run_timer_tests(void);

int main(void) {

    printf("=== Running C11 Portable Microkernel Unit Tests ===\n");

    run_scheduler_tests();
    run_ipc_tests();
    run_sync_tests();
    run_timer_tests();

    printf("=== All Unit Tests Passed Successfully! ===\n");

    return 0;
}
