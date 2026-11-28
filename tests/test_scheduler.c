#include <assert.h>
#include <stdio.h>
#include "kernel.h"
#include "task.h"

typedef struct {
    int execution_steps;
} test_task_ctx_t;

static uint8_t sample_worker_task(
    struct pt_s *pt,
    void *arg) {

    test_task_ctx_t *ctx = (test_task_ctx_t *)arg;

    PT_BEGIN(pt);
    ctx->execution_steps++;
    PT_YIELD(pt);
    ctx->execution_steps++;
    PT_END(pt);
}

void run_scheduler_tests(void) {

    scheduler_init();

    test_task_ctx_t ctx1 = { .execution_steps = 0 };
    test_task_ctx_t ctx2 = { .execution_steps = 0 };
    uint8_t id1 = 0u, id2 = 0u;

    assert(task_create(sample_worker_task, &ctx1, &id1) == KERNEL_OK);
    assert(task_create(sample_worker_task, &ctx2, &id2) == KERNEL_OK);
    assert(task_get_state(id1) == TASK_READY);

    assert(scheduler_step() == true);
    assert(ctx1.execution_steps == 1);
    assert(ctx2.execution_steps == 0);
    assert(task_get_state(id1) == TASK_READY);

    assert(scheduler_step() == true);
    assert(ctx1.execution_steps == 1);
    assert(ctx2.execution_steps == 1);

    assert(scheduler_step() == true);
    assert(ctx1.execution_steps == 2);
    assert(task_get_state(id1) == TASK_TERMINATED);

    assert(scheduler_step() == true);
    assert(ctx2.execution_steps == 2);
    assert(task_get_state(id2) == TASK_TERMINATED);

    assert(scheduler_step() == false);

    printf("[PASS] test_scheduler\n");
}
