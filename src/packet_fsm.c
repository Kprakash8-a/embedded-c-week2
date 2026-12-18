#include "packet_fsm.h"

static FsmState_t handle_wait_sof(PacketParser_t *ctx, uint8_t rx_byte) {
    if (rx_byte == 0xAAU) {
        ctx->bytes_read  = 0U;
        ctx->running_crc = 0U;
        return STATE_READ_LEN;
    }
    return STATE_WAIT_SOF;
}

static FsmState_t handle_read_len(PacketParser_t *ctx, uint8_t rx_byte) {
    if (rx_byte >= 1U && rx_byte <= 4U) {
        ctx->expected_len = rx_byte;
        ctx->running_crc ^= rx_byte;
        return STATE_READ_PAYLOAD;
    }
    return STATE_WAIT_SOF; // Invalid length -> resync
}

static FsmState_t handle_read_payload(PacketParser_t *ctx, uint8_t rx_byte) {
    ctx->payload[ctx->bytes_read++] = rx_byte;
    ctx->running_crc ^= rx_byte;
    if (ctx->bytes_read >= ctx->expected_len) {
        return STATE_VERIFY_CRC;
    }
    return STATE_READ_PAYLOAD;
}

static FsmState_t handle_verify_crc(PacketParser_t *ctx, uint8_t rx_byte) {
    if (rx_byte == ctx->running_crc) {
        ctx->valid_packets++;
    } else {
        ctx->crc_errors++;
    }
    return STATE_WAIT_SOF;
}

// O(1) Function-Pointer Lookup Table (avoids huge nested switch-case blocks)
static const StateHandler_t state_table[STATE_COUNT] = {
    [STATE_WAIT_SOF]     = handle_wait_sof,
    [STATE_READ_LEN]     = handle_read_len,
    [STATE_READ_PAYLOAD] = handle_read_payload,
    [STATE_VERIFY_CRC]   = handle_verify_crc,
};

void fsm_init(PacketParser_t *ctx) {
    ctx->state         = STATE_WAIT_SOF;
    ctx->expected_len  = 0U;
    ctx->bytes_read    = 0U;
    ctx->running_crc   = 0U;
    ctx->valid_packets = 0U;
    ctx->crc_errors    = 0U;
}

void fsm_step(PacketParser_t *ctx, uint8_t rx_byte) {
    if (ctx->state < STATE_COUNT) {
        ctx->state = state_table[ctx->state](ctx, rx_byte);
    } else {
        ctx->state = STATE_WAIT_SOF;
    }
}
