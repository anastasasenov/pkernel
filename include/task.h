/** pkernel : task */

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stdatomic.h>
#include "kernel.h"
#include "pt.h"

/* task states */
typedef enum {
    TASK_UNUSED     = 0u,
    TASK_READY      = 1u,
    TASK_RUNNING    = 2u,
    TASK_BLOCKED    = 3u,
    TASK_TERMINATED = 4u
} task_state_t;

/* task entry point */
typedef uint8_t (*task_fn_t)(struct pt_s *pt, void *arg);

/* task control block */
typedef struct {
    uint8_t id;
    atomic_uint_fast8_t state;
    struct pt_s pt;
    task_fn_t entry;
    void *arg;
} tcb_t;

/* task api */
void scheduler_init(void);
k_status_t task_create(task_fn_t entry, void *arg, uint8_t *out_id);
void task_unblock(uint8_t task_id);
task_state_t task_get_state(uint8_t task_id);
bool scheduler_step(void);


