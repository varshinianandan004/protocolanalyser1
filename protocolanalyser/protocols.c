#include <stdio.h>
#include "protocols.h"
#include "ringbuf.h"
#include <stdint.h>  

DecoderFn decoders[] = {
    dummy_decode,  // 0: LoRa
    modbus_decode, // 1: UART/Modbus  
    dummy_decode,  // 2: I2C
    dummy_decode   // 3: CAN
};

uint8_t modbus_decode(Packet* p) {
    if (p->len < 4) return 0;
    
    uint8_t slave_id = p->data[0];
    uint8_t func_code = p->data[1];
    
    switch (func_code) {
        case 0x01:
            printf("[Modbus] Slave %d: Read %d Coils\n", slave_id, p->data[4]);
            break;
        case 0x03:
            printf("[Modbus] Slave %d: Read %d Holding Regs\n", slave_id, p->data[4]);
            break;
        case 0x06:
            printf("[Modbus] Slave %d: Write Reg 0x%04X=0x%04X\n", slave_id,
                   (p->data[2] << 8) | p->data[3],
                   (p->data[4] << 8) | p->data[5]);
            break;
        default:
            printf("[Modbus] Slave %d: Unknown FC=0x%02X\n", slave_id, func_code);
    }
    return 1;
}

uint8_t dummy_decode(Packet* p) {
    printf("[%lu] Type %d: %d bytes\n", p->ts, p->type, p->len);
    return 1;
}