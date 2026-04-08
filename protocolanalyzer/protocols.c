#include <stdio.h>
#include <string.h>
#include "protocols.h"
#include "ringbuf.h"
#include <stdint.h>

extern volatile int benchmarking;

DecoderFn decoders[] = {
    lora_decode,    // 0: LoRa
    modbus_decode,  // 1: UART/Modbus
    i2c_decode,     // 2: I2C
    can_decode      // 3: CAN
};

// LoRa decoder — payload is a human-readable string
uint8_t lora_decode(Packet* p) {
    if (p->len == 0) return 0;
    // Ensure null terminated before printing
    char buf[PKT_SIZE + 1];
    memcpy(buf, p->data, p->len);
    buf[p->len] = '\0';
    if (!benchmarking) printf("[LoRa] %s\n", buf);
    return 1;
}

// Modbus RTU decoder (fixed off-by-one bug)
uint8_t modbus_decode(Packet* p) {
    if (p->len < 4) return 0;

    uint8_t slave_id  = p->data[0];
    uint8_t func_code = p->data[1];

    if (benchmarking) return 1;
    switch (func_code) {
        case 0x01:
            printf("[Modbus] Slave %d: Read %d Coils\n",
                   slave_id,
                   (p->data[4] << 8) | p->data[5]);  // fixed: 2-byte count
            break;
        case 0x03:
            printf("[Modbus] Slave %d: Read %d Holding Regs @ addr 0x%04X\n",
                   slave_id,
                   (p->data[4] << 8) | p->data[5],   // fixed: 2-byte count
                   (p->data[2] << 8) | p->data[3]);   // start address
            break;
        case 0x06:
            printf("[Modbus] Slave %d: Write Reg 0x%04X = 0x%04X\n",
                   slave_id,
                   (p->data[2] << 8) | p->data[3],
                   (p->data[4] << 8) | p->data[5]);
            break;
        default:
            printf("[Modbus] Slave %d: Unknown FC=0x%02X\n", slave_id, func_code);
    }
    return 1;
}

// I2C decoder — first byte is device address, rest is register data
uint8_t i2c_decode(Packet* p) {
    if (p->len < 2) return 0;

    uint8_t device_addr = p->data[0];
    uint8_t reg         = p->data[1];

    if (benchmarking) return 1;
    printf("[I2C] Device 0x%02X | Reg 0x%02X | Data:", device_addr, reg);
    for (int i = 2; i < p->len; i++) {
        printf(" %02X", p->data[i]);
    }
    printf(" (%d bytes)\n", p->len);
    return 1;
}

// CAN decoder — first 2 bytes = CAN ID, rest = data bytes
uint8_t can_decode(Packet* p) {
    if (p->len < 3) return 0;

    uint16_t can_id = (p->data[0] << 8) | p->data[1];

    if (benchmarking) return 1;
    printf("[CAN] ID=0x%04X | Data:", can_id);
    for (int i = 2; i < p->len; i++) {
        printf(" %02X", p->data[i]);
    }
    printf(" (%d bytes)\n", p->len - 2);
    return 1;
}
