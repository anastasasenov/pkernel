#include <assert.h>
#include <stdio.h>
#include "sync.h"

void run_sync_tests(void) {

    k_mutex_t mtx;
    k_mutex_init(&mtx);
    assert(k_mutex_trylock(&mtx) == true);
    assert(k_mutex_trylock(&mtx) == false);
    k_mutex_unlock(&mtx);
    assert(k_mutex_trylock(&mtx) == true);

    k_sem_t sem;
    k_sem_init(&sem, 1, 2);
    assert(k_sem_trytake(&sem) == true);
    assert(k_sem_trytake(&sem) == false);
    assert(k_sem_give(&sem) == KERNEL_OK);
    assert(k_sem_give(&sem) == KERNEL_OK);
    assert(k_sem_give(&sem) == KERNEL_ERR_FULL);

    k_event_t evt;
    k_event_init(&evt);
    k_event_set(&evt, 0x05u);
    assert(k_event_check(&evt, 0x01u, false) == true);
    assert(k_event_check(&evt, 0x07u, true) == false);
    assert(k_event_check(&evt, 0x05u, true) == true);
    k_event_clear(&evt, 0x01u);
    assert(k_event_check(&evt, 0x01u, false) == false);

    printf("[PASS] test_sync\n");
}
