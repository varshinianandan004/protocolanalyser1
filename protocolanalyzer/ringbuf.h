#ifndef RINGBUF_H
#define RINGBUF_H
#include <stdint.h>

#define NUM_PACKETS 5000       // 5K packet ring buffer
#define PKT_SIZE 256

typedef struct {
    uint64_t ts;           // Timestamp (microseconds)
    uint8_t type;          // 0=LoRa, 1=Modbus/UART, 2=I2C, 3=CAN
    uint8_t len;           // Data length
    uint8_t data[PKT_SIZE];
} Packet;

extern Packet ringbuf[NUM_PACKETS];
extern volatile int head, tail;

void ringbuf_push(Packet* pkt);
int  ringbuf_pop(Packet* pkt);
int  ringbuf_count(void);

#endif
