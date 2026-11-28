/** pkernel : ipc */

#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdatomic.h>
#include "kernel.h"
#include "pt.h"

/* ipc mesage */
typedef struct {
    uint8_t sender_id;
    uint16_t type;
    uintptr_t payload;
} k_msg_t;

/* lock-free atomic ring-buffer queue */
typedef struct {
    k_msg_t buffer[CONFIG_QUEUE_SIZE];
    atomic_size_t head;
    atomic_size_t tail;
} k_queue_t;

/* ipc api */
void k_ipc_init(k_queue_t *queue);
k_status_t k_ipc_send(k_queue_t *queue, const k_msg_t *msg);
k_status_t k_ipc_recv(k_queue_t *queue, k_msg_t *out_msg);
size_t k_ipc_count(const k_queue_t *queue);

/* coroutine macros */
#define PT_IPC_SEND(pt, queue, msg_ptr) \
    PT_WAIT_UNTIL((pt), k_ipc_send((queue), (msg_ptr)) == KERNEL_OK)

#define PT_IPC_RECV(pt, queue, out_msg_ptr) \
    PT_WAIT_UNTIL((pt), k_ipc_recv((queue), (out_msg_ptr)) == KERNEL_OK)

