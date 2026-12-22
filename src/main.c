#include <stdio.h>
#include "ring_buffer.h"
#include "packet_fsm.h"

int main(void) {
    RingBuffer_t rx_rb;
    rb_init(&rx_rb);
    if (!rb_is_empty(&rx_rb)) return 1;

    for (uint8_t i = 0U; i < RING_BUF_SIZE; i++) {
        if (!rb_push(&rx_rb, (uint8_t)(0x10U + i))) return 2;
    }
    if (!rb_is_full(&rx_rb)) return 3;
    if (rb_push(&rx_rb, 0xFFU)) return 4;

    uint8_t val = 0U;
    for (uint8_t i = 0U; i < 3U; i++) {
        if (!rb_pop(&rx_rb, &val) || val != (uint8_t)(0x10U + i)) return 5;
    }
    if (!rb_push(&rx_rb, 0xA1U)) return 6;
    if (!rb_push(&rx_rb, 0xA2U)) return 7;
    if (!rb_push(&rx_rb, 0xA3U)) return 8;
    if (!rb_is_full(&rx_rb)) return 9;
    printf("[PASS] Test 1: Circular Ring Buffer passed full, overflow, and wrap-around checks\n");

    PacketParser_t parser;
    fsm_init(&parser);

    // 1. Feed Valid Packet #1: [SOF=0xAA] [LEN=2] [0x55] [0x0F] [CRC = 2 ^ 0x55 ^ 0x0F = 0x58]
    const uint8_t pkt1[] = { 0x00U, 0x12U, 0xAAU, 0x02U, 0x55U, 0x0FU, 0x58U };
    for (size_t i = 0U; i < sizeof(pkt1); i++) {
        fsm_step(&parser, pkt1[i]);
    }
    if (parser.valid_packets != 1U || parser.crc_errors != 0U) return 10;
    if (parser.payload[0] != 0x55U || parser.payload[1] != 0x0FU) return 11;

    // 2. Feed Corrupted Packet #2: [SOF=0xAA] [LEN=1] [0x77] [BAD_CRC=0xFF]
    const uint8_t pkt2[] = { 0xAAU, 0x01U, 0x77U, 0xFFU };
    for (size_t i = 0U; i < sizeof(pkt2); i++) {
        fsm_step(&parser, pkt2[i]);
    }
    if (parser.valid_packets != 1U || parser.crc_errors != 1U) return 12;
    printf("[PASS] Test 2: Function-Pointer FSM parsed valid frame & caught CRC error\n");

    printf("\nSUMMARY: ALL EMBEDDED C WEEK 2 TESTS PASSED!\n");
    return 0;
}
