#include <stdint.h>
#include <string.h>
#include <stdatomic.h>
#include "ringbuf.h"

Packet ringbuf[NUM_PACKETS];
volatile int head = 0, tail = 0;

void ringbuf_push(Packet* pkt) {
    int idx = atomic_fetch_add(&head, 1) % NUM_PACKETS;
    memcpy(&ringbuf[idx], pkt, sizeof(Packet));
}

int ringbuf_pop(Packet* pkt) {
    if (tail == atomic_load(&head)) return 0;  // Empty
    int idx = tail++ % NUM_PACKETS;
    memcpy(pkt, &ringbuf[idx], sizeof(Packet));
    return 1;
}

int ringbuf_count(void) {
    return (atomic_load(&head) - tail + NUM_PACKETS) % NUM_PACKETS;
}
