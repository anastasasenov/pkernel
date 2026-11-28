/** kernel : scheduler-impl */

#include "task.h"

static tcb_t task_pool[CONFIG_MAX_TASKS];
static size_t rr_cursor = 0u;

void scheduler_init(void) {

    rr_cursor = 0u;
    for (size_t i = 0u; i < CONFIG_MAX_TASKS; ++i) {
        task_pool[i].id = (uint8_t)i;
        atomic_init(&task_pool[i].state, (uint_fast8_t)TASK_UNUSED);
        PT_INIT(&task_pool[i].pt);
        task_pool[i].entry = NULL;
        task_pool[i].arg = NULL;
    }
}

k_status_t task_create(
    task_fn_t entry,
    void *arg,
    uint8_t *out_id) {

    if (entry == NULL) {
        return KERNEL_ERR_INVAL;
    }

    for (size_t i = 0u; i < CONFIG_MAX_TASKS; ++i) {
        uint_fast8_t expected = (uint_fast8_t)TASK_UNUSED;
        if (atomic_compare_exchange_strong_explicit(
                &task_pool[i].state,
                &expected,
                (uint_fast8_t)TASK_READY,
                memory_order_acquire,
                memory_order_relaxed)) {

            PT_INIT(&task_pool[i].pt);
            task_pool[i].entry = entry;
            task_pool[i].arg = arg;

            if (out_id != NULL) {
                *out_id = (uint8_t)i;
            }
            return KERNEL_OK;
        }
    }

    return KERNEL_ERR_NOMEM;
}

void task_unblock(
    uint8_t task_id) {

    if (task_id >= CONFIG_MAX_TASKS) {
        return;
    }
    uint_fast8_t expected = (uint_fast8_t)TASK_BLOCKED;
    atomic_compare_exchange_strong_explicit(
        &task_pool[task_id].state,
        &expected,
        (uint_fast8_t)TASK_READY,
        memory_order_release,
        memory_order_relaxed);
}

task_state_t task_get_state(
    uint8_t task_id) {

    if (task_id >= CONFIG_MAX_TASKS) {
        return TASK_UNUSED;
    }
    return (task_state_t)atomic_load_explicit(&task_pool[task_id].state, memory_order_acquire);
}

bool scheduler_step(void) {

    bool executed_any = false;

    for (size_t offset = 0u; offset < CONFIG_MAX_TASKS; ++offset) {
        size_t idx = (rr_cursor + offset) % CONFIG_MAX_TASKS;
        tcb_t *tcb = &task_pool[idx];

        uint_fast8_t state = atomic_load_explicit(&tcb->state, memory_order_acquire);

        /* Cooperative polling: both READY and WAITING/BLOCKED coroutines are polled */
        if (state == (uint_fast8_t)TASK_READY || state == (uint_fast8_t)TASK_BLOCKED) {
            atomic_store_explicit(&tcb->state, (uint_fast8_t)TASK_RUNNING, memory_order_release);

            uint8_t pt_res = tcb->entry(&tcb->pt, tcb->arg);
            executed_any = true;

            if (pt_res == PT_YIELDED) {
                atomic_store_explicit(&tcb->state, (uint_fast8_t)TASK_READY, memory_order_release);
            } else if (pt_res == PT_WAITING) {
                atomic_store_explicit(&tcb->state, (uint_fast8_t)TASK_BLOCKED, memory_order_release);
            } else {
                /* PT_EXITED or PT_ENDED */
                atomic_store_explicit(&tcb->state, (uint_fast8_t)TASK_TERMINATED, memory_order_release);
            }

            /* Advance round-robin cursor past the executed task */
            rr_cursor = (idx + 1u) % CONFIG_MAX_TASKS;
            return executed_any;
        }
    }

    return executed_any;
}
