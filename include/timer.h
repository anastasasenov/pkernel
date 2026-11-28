/** pkernel : timer */

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stdatomic.h>
#include "pt.h"

/* timer structure */
typedef struct {
    uint64_t start_tick;
    uint64_t duration_ticks;
    bool periodic;
    atomic_bool active;
} k_timer_t;

/* timer api */
void timer_subsystem_init(void);
void kernel_tick_isr(void);
uint64_t kernel_get_ticks(void);

void k_timer_start(k_timer_t *timer, uint64_t duration_ticks, bool periodic);
void k_timer_stop(k_timer_t *timer);
bool k_timer_expired(k_timer_t *timer);

/* coroutine macro */
#define PT_TIMER_DELAY(pt, timer, ticks)                    \
    do {                                                    \
        k_timer_start((timer), (ticks), false);             \
        PT_WAIT_UNTIL((pt), k_timer_expired(timer));        \
    } while (0)

