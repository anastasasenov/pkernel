/** pkernel : timer-impl */

#include "timer.h"
#include <stddef.h>

static atomic_uint_fast64_t sys_ticks;

void timer_subsystem_init(void) {

    atomic_init(&sys_ticks, 0u);
}

void kernel_tick_isr(void) {

    atomic_fetch_add_explicit(&sys_ticks, 1u, memory_order_relaxed);
}

uint64_t kernel_get_ticks(void) {

    return atomic_load_explicit(&sys_ticks, memory_order_acquire);
}

void k_timer_start(
    k_timer_t *timer,
    uint64_t duration_ticks,
    bool periodic) {

    if (timer == NULL) {
        return;
    }
    timer->start_tick = kernel_get_ticks();
    timer->duration_ticks = duration_ticks;
    timer->periodic = periodic;
    atomic_store_explicit(&timer->active, true, memory_order_release);
}

void k_timer_stop(
    k_timer_t *timer) {

    if (timer == NULL) {
        return;
    }
    atomic_store_explicit(&timer->active, false, memory_order_release);
}

bool k_timer_expired(
    k_timer_t *timer) {

    if (timer == NULL) {
        return false;
    }
    if (!atomic_load_explicit(&timer->active, memory_order_acquire)) {
        return false;
    }

    uint64_t now = kernel_get_ticks();
    /* Unsigned subtraction handles 64-bit tick wrap-around safely */
    if ((now - timer->start_tick) >= timer->duration_ticks) {
        if (timer->periodic) {
            timer->start_tick = now;
        } else {
            atomic_store_explicit(&timer->active, false, memory_order_release);
        }
        return true;
    }

    return false;
}

