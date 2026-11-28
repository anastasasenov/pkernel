#include <assert.h>
#include <stdio.h>
#include "ipc.h"

void run_ipc_tests(void) {

    k_queue_t q;
    k_ipc_init(&q);

    assert(k_ipc_count(&q) == 0u);

    k_msg_t rx;
    assert(k_ipc_recv(&q, &rx) == KERNEL_ERR_EMPTY);

    for (uint16_t i = 0u; i < CONFIG_QUEUE_SIZE; ++i) {
        k_msg_t tx = { .sender_id = 1u, .type = i, .payload = (uintptr_t)(i * 10u) };
        assert(k_ipc_send(&q, &tx) == KERNEL_OK);
    }
    assert(k_ipc_count(&q) == CONFIG_QUEUE_SIZE);

    k_msg_t extra = { .sender_id = 1u, .type = 99u, .payload = 0u };
    assert(k_ipc_send(&q, &extra) == KERNEL_ERR_FULL);

    for (uint16_t i = 0u; i < CONFIG_QUEUE_SIZE; ++i) {
        assert(k_ipc_recv(&q, &rx) == KERNEL_OK);
        assert(rx.type == i);
        assert(rx.payload == (uintptr_t)(i * 10u));
    }
    assert(k_ipc_count(&q) == 0u);

    printf("[PASS] test_ipc\n");
}
