/** pkernel : ipc-impl */

#include "ipc.h"

void k_ipc_init(
    k_queue_t *queue) {

    if (queue != NULL) {
        atomic_init(&queue->head, 0u);
        atomic_init(&queue->tail, 0u);
    }
}

k_status_t k_ipc_send(
    k_queue_t *queue,
    const k_msg_t *msg) {

    if (queue == NULL || msg == NULL) {
        return KERNEL_ERR_INVAL;
    }

    size_t head = atomic_load_explicit(&queue->head, memory_order_relaxed);
    size_t tail = atomic_load_explicit(&queue->tail, memory_order_acquire);

    if ((head - tail) >= CONFIG_QUEUE_SIZE) {
        return KERNEL_ERR_FULL;
    }

    queue->buffer[head % CONFIG_QUEUE_SIZE] = *msg;
    atomic_store_explicit(&queue->head, head + 1u, memory_order_release);
    return KERNEL_OK;
}

k_status_t k_ipc_recv(
    k_queue_t *queue,
    k_msg_t *out_msg) {

    if (queue == NULL || out_msg == NULL) {
        return KERNEL_ERR_INVAL;
    }

    size_t tail = atomic_load_explicit(&queue->tail, memory_order_relaxed);
    size_t head = atomic_load_explicit(&queue->head, memory_order_acquire);

    if (head == tail) {
        return KERNEL_ERR_EMPTY;
    }

    *out_msg = queue->buffer[tail % CONFIG_QUEUE_SIZE];
    atomic_store_explicit(&queue->tail, tail + 1u, memory_order_release);
    return KERNEL_OK;
}

size_t k_ipc_count(
    const k_queue_t *queue) {

    if (queue == NULL) {
        return 0u;
    }
    size_t head = atomic_load_explicit(&queue->head, memory_order_acquire);
    size_t tail = atomic_load_explicit(&queue->tail, memory_order_acquire);
    return head - tail;
}


