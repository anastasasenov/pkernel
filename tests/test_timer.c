#include <assert.h>
#include <stdio.h>
#include "timer.h"

void run_timer_tests(void) {

    timer_subsystem_init();
    assert(kernel_get_ticks() == 0u);

    k_timer_t one_shot;
    k_timer_start(&one_shot, 5u, false);

    for (int i = 0; i < 4; ++i) {
        kernel_tick_isr();
        assert(k_timer_expired(&one_shot) == false);
    }

    kernel_tick_isr();
    assert(k_timer_expired(&one_shot) == true);

    assert(k_timer_expired(&one_shot) == false);

    k_timer_t periodic;
    k_timer_start(&periodic, 3u, true);
    kernel_tick_isr();
    kernel_tick_isr();
    assert(k_timer_expired(&periodic) == false);
    kernel_tick_isr();
    assert(k_timer_expired(&periodic) == true);

    kernel_tick_isr();
    kernel_tick_isr();
    assert(k_timer_expired(&periodic) == false);
    kernel_tick_isr();
    assert(k_timer_expired(&periodic) == true);

    printf("[PASS] test_timer\n");
}
