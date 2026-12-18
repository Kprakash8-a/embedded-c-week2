#include <stdio.h>
#include <assert.h>
#include "ring_buffer.h"
#include "packet_fsm.h"

int main(void) {
    // 1. Test Lock-Free Ring Buffer (Fill, Overflow Check, Wrap-Around, Drain)
    RingBuffer_t rx_rb;
    rb_init(&rx_rb);
    assert(rb_is_empty(&rx_rb) == true);

    for (uint8_t i = 0U; i < RING_BUF_SIZE; i++) {
        assert(rb_push(&rx_rb, (uint8_t)(0x10U + i)) == true);
    }
    assert(rb_is_full(&rx_rb) == true);
    assert(rb_push(&rx_rb, 0xFFU) == false); // Must reject push when full

    // Pop 3 bytes, push 3 new bytes to verify pointer wrap-around
    uint8_t val = 0U;
    for (uint8_t i = 0U; i < 3U; i++) {
        assert(rb_pop(&rx_rb, &val) == true);
        assert(val == (uint8_t)(0x10U + i));
    }
    assert(rb_push(&rx_rb, 0xA1U) == true);
    assert(rb_push(&rx_rb, 0xA2U) == true);
    assert(rb_push(&rx_rb, 0xA3U) == true);
    assert(rb_is_full(&rx_rb) == true);
    printf("[PASS] Test 1: Circular Ring Buffer passed full, overflow, and wrap-around checks\n");

    // 2. Test Function-Pointer Packet Parser FSM
    // Frame format: [SOF=0xAA] [LEN=2] [D0=0x55] [D1=0x0F] [CRC = 2 ^ 0x55 ^ 0x0F = 0x58]
    PacketParser_t parser;
    fsm_init(&parser);

    const uint8_t stream[] = {
        0x00U, 0x12U,                   // Noise bytes before SOF
        0xAAU, 0x02U, 0x55U, 0x0FU, 0x58U, // Valid Packet #1
        0xAAU, 0x01U, 0x77U, 0xFFU         // Corrupted Packet #2 (bad CRC)
    };

    for (size_t i = 0U; i < sizeof(stream); i++) {
        fsm_step(&parser, stream[i]);
    }

    assert(parser.valid_packets == 1U);
    assert(parser.crc_errors == 1U);
    assert(parser.payload[0] == 0x55U && parser.payload[1] == 0x0FU);
    printf("[PASS] Test 2: Function-Pointer FSM parsed valid frame & caught CRC error\n");

    printf("\nSUMMARY: ALL EMBEDDED C WEEK 2 TESTS PASSED!\n");
    return 0;
}
