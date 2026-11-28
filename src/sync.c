/** kernel : sync-impl */

#include "sync.h"

void k_mutex_init(
    k_mutex_t *mutex) {

    if (mutex != NULL) {
        atomic_flag_clear_explicit(&mutex->locked, memory_order_relaxed);
    }
}

bool k_mutex_trylock(
    k_mutex_t *mutex) {

    if (mutex == NULL) {
        return false;
    }
    /* Returns true if the flag was previously clear (lock acquired) */
    return !atomic_flag_test_and_set_explicit(&mutex->locked, memory_order_acquire);
}

void k_mutex_unlock(
    k_mutex_t *mutex) {

    if (mutex != NULL) {
        atomic_flag_clear_explicit(&mutex->locked, memory_order_release);
    }
}

void k_sem_init(
    k_sem_t *sem,
    int32_t initial_count,
    int32_t max_count) {

    if (sem != NULL) {
        sem->max_count = max_count;
        atomic_init(&sem->count, initial_count);
    }
}

bool k_sem_trytake(
    k_sem_t *sem) {

    if (sem == NULL) {
        return false;
    }

    int_fast32_t current = atomic_load_explicit(&sem->count, memory_order_relaxed);
    while (current > 0) {
        if (atomic_compare_exchange_weak_explicit(
                &sem->count,
                &current,
                current - 1,
                memory_order_acquire,
                memory_order_relaxed)) {
            return true;
        }
    }
    return false;
}

k_status_t k_sem_give(
    k_sem_t *sem) {

    if (sem == NULL) {
        return KERNEL_ERR_INVAL;
    }

    int_fast32_t current = atomic_load_explicit(&sem->count, memory_order_relaxed);
    while (current < sem->max_count) {
        if (atomic_compare_exchange_weak_explicit(
                &sem->count,
                &current,
                current + 1,
                memory_order_release,
                memory_order_relaxed)) {
            return KERNEL_OK;
        }
    }
    return KERNEL_ERR_FULL;
}

void k_event_init(
    k_event_t *event) {

    if (event != NULL) {
        atomic_init(&event->flags, 0u);
    }
}

void k_event_set(
    k_event_t *event,
    uint32_t mask) {

    if (event != NULL) {
        atomic_fetch_or_explicit(&event->flags, mask, memory_order_release);
    }
}

void k_event_clear(
    k_event_t *event,
    uint32_t mask) {

    if (event != NULL) {
        atomic_fetch_and_explicit(&event->flags, ~mask, memory_order_release);
    }
}

bool k_event_check(
    k_event_t *event,
    uint32_t mask,
    bool wait_all) {

    if (event == NULL || mask == 0u) {
        return false;
    }

    uint_fast32_t current = atomic_load_explicit(&event->flags, memory_order_acquire);
    if (wait_all) {
        return (current & mask) == mask;
    }
    return (current & mask) != 0u;
}
