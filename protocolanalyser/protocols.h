
#ifndef PROTOCOLS_H
#define PROTOCOLS_H

#include <stdint.h>  
#include "ringbuf.h"

typedef uint8_t (*DecoderFn)(Packet* pkt);

extern DecoderFn decoders[];

// Modbus decoder (50+ protocols would use this pattern)
uint8_t modbus_decode(Packet* p);
uint8_t dummy_decode(Packet* p);  // LoRa/CAN/I2C placeholders

#endif
