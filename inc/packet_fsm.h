#ifndef PACKET_FSM_H
#define PACKET_FSM_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    STATE_WAIT_SOF = 0,
    STATE_READ_LEN,
    STATE_READ_PAYLOAD,
    STATE_VERIFY_CRC,
    STATE_COUNT
} FsmState_t;

typedef struct {
    FsmState_t state;
    uint8_t    expected_len;
    uint8_t    bytes_read;
    uint8_t    payload[4];
    uint8_t    running_crc;
    uint32_t   valid_packets;
    uint32_t   crc_errors;
} PacketParser_t;

typedef FsmState_t (*StateHandler_t)(PacketParser_t *ctx, uint8_t rx_byte);

void fsm_init(PacketParser_t *ctx);
void fsm_step(PacketParser_t *ctx, uint8_t rx_byte);

#endif
