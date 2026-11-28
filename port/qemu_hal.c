/** pkernel : hal-impl x86 
    consumer / producer - demo
 */

#include "kernel.h"
#include "task.h"
#include "ipc.h"
#include "timer.h"

/* x86 VGA text buffer */
#define VGA_BUFFER_ADDR ((volatile uint16_t *)0x000B8000u)
#define VGA_WIDTH       80u
#define VGA_HEIGHT      25u

static size_t vga_cursor = 0u;
static k_queue_t demo_queue;

void hal_init(void) {

    /* clear 80x25 vga screen */
    for (size_t i = 0u; i < VGA_WIDTH * VGA_HEIGHT; ++i) {
        /** VGA_BUFFER_ADDR[i] = (uint16_t)' ' | (uint16_t)(0x07u << 8); */
        VGA_BUFFER_ADDR[i] = (uint16_t)((uint16_t)' ' | (uint16_t)(0x07u << 8));
    }
    vga_cursor = 0u;
}

void hal_console_putc(
    char c) {

    if (c == '\n') {
        vga_cursor = (vga_cursor / VGA_WIDTH + 1u) * VGA_WIDTH;
    } else {
        /**VGA_BUFFER_ADDR[vga_cursor++] = (uint16_t)(uint8_t)c | (uint16_t)(0x0Au << 8);*/
        VGA_BUFFER_ADDR[vga_cursor++] = (uint16_t)((uint16_t)(uint8_t)c | (uint16_t)(0x0Au << 8));
    }

    if (vga_cursor >= VGA_WIDTH * VGA_HEIGHT) {
        vga_cursor = 0u;
    }
}

void hal_idle(void) {

    /* delay so messages don't scroll too fast */
    for (volatile uint32_t d = 0u; d < 100000u; ++d) {
    }
    kernel_tick_isr();
}

/* producer */
static uint8_t producer_task(
    struct pt_s *pt,
    void *arg) {

    static k_timer_t delay_timer;
    static uint32_t counter = 0u;
    (void)arg;

    PT_BEGIN(pt);
    for (;;) {
        PT_TIMER_DELAY(pt, &delay_timer, 50u);

        k_msg_t msg = {
            .sender_id = 0u,
            .type = 1u,
            .payload = (uintptr_t)(++counter)
        };
        PT_IPC_SEND(pt, &demo_queue, &msg);
        kernel_print("[ producer coroutine ] Sent message\n");
    }
    PT_END(pt);
}

/* consumer */
static uint8_t consumer_task(
    struct pt_s *pt,
    void *arg) {

    static k_msg_t rx_msg;
    (void)arg;

    PT_BEGIN(pt);
    for (;;) {
        PT_IPC_RECV(pt, &demo_queue, &rx_msg);
        kernel_print("[ consumer coroutine ] Received message\n");
    }
    PT_END(pt);
}

/* freestanding entry point specified via -Wl,-e,hal_entry */
void hal_entry(void) {
    kernel_init();
    k_ipc_init(&demo_queue);

    kernel_print("C11 Portable Stackless Microkernel Booted on QEMU x86_64 (PVH)!\n");

    task_create(producer_task, NULL, NULL);
    task_create(consumer_task, NULL, NULL);

    kernel_start();
}

/* Xen/QEMU PVH ELF Note (type 18 = XEN_ELFNOTE_PHYS32_ENTRY) */
struct __attribute__((packed, aligned(4))) pvh_elf_note {
    uint32_t namesz;
    uint32_t descsz;
    uint32_t type;
    char     name[4];
    void   (*entry)(void);
};

__attribute__((section(".note.pvh"), used))
const struct pvh_elf_note qemu_pvh_note = {
    .namesz = 4u,
    .descsz = 4u, /* must be 32-bit physical entry address */
    .type   = 18u,
    .name   = "Xen",
    .entry  = hal_entry
};
