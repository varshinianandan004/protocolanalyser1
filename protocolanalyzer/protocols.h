#ifndef PROTOCOLS_H
#define PROTOCOLS_H
#include <stdint.h>
#include "ringbuf.h"

typedef uint8_t (*DecoderFn)(Packet* pkt);
extern DecoderFn decoders[];

uint8_t lora_decode(Packet* p);
uint8_t modbus_decode(Packet* p);
uint8_t i2c_decode(Packet* p);
uint8_t can_decode(Packet* p);

#endif
