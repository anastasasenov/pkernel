/** pkernel : kernel */

#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* constants */
#define CONFIG_MAX_TASKS    16u
#define CONFIG_QUEUE_SIZE   16u

/* return status codes */
typedef enum {
    KERNEL_OK         =  0,
    KERNEL_ERR_NOMEM  = -1,
    KERNEL_ERR_INVAL  = -2,
    KERNEL_ERR_FULL   = -3,
    KERNEL_ERR_EMPTY  = -4,
    KERNEL_ERR_BUSY   = -5
} k_status_t;

/* hardware abstraction layer */
void hal_init(void);
void hal_idle(void);
void hal_console_putc(char c);

/* kernel api */
void kernel_init(void);
void kernel_start(void);
void kernel_print(const char *str);


