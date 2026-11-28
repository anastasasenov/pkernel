/** pkernel : sync */

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stdatomic.h>
#include "kernel.h"
#include "pt.h"

/** atomic spin-mutex */
typedef struct {
    atomic_flag locked;
} k_mutex_t;

/** atomic counting semaphore */
typedef struct {
    atomic_int_fast32_t count;
    int32_t max_count;
} k_sem_t;

/** atomic 32-bit event flags */
typedef struct {
    atomic_uint_fast32_t flags;
} k_event_t;

/** mutex api */
void k_mutex_init(k_mutex_t *mutex);
bool k_mutex_trylock(k_mutex_t *mutex);
void k_mutex_unlock(k_mutex_t *mutex);

#define PT_MUTEX_LOCK(pt, mutex) PT_WAIT_UNTIL((pt), k_mutex_trylock(mutex))

/** semaphore api */
void k_sem_init(k_sem_t *sem, int32_t initial_count, int32_t max_count);
bool k_sem_trytake(k_sem_t *sem);
k_status_t k_sem_give(k_sem_t *sem);

#define PT_SEM_TAKE(pt, sem) PT_WAIT_UNTIL((pt), k_sem_trytake(sem))

/** Event flags api */
void k_event_init(k_event_t *event);
void k_event_set(k_event_t *event, uint32_t mask);
void k_event_clear(k_event_t *event, uint32_t mask);
bool k_event_check(k_event_t *event, uint32_t mask, bool wait_all);

#define PT_EVENT_WAIT(pt, event, mask, wait_all) \
    PT_WAIT_UNTIL((pt), k_event_check((event), (mask), (wait_all)))


