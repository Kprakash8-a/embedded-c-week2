#include "ring_buffer.h"

void rb_init(RingBuffer_t *rb) {
    rb->head = 0U;
    rb->tail = 0U;
}

uint32_t rb_count(const RingBuffer_t *rb) {
    // Unsigned wrap-around subtraction works cleanly across 32-bit rollover!
    return (rb->head - rb->tail);
}

bool rb_is_empty(const RingBuffer_t *rb) {
    return (rb->head == rb->tail);
}

bool rb_is_full(const RingBuffer_t *rb) {
    return (rb_count(rb) == RING_BUF_SIZE);
}

bool rb_push(RingBuffer_t *rb, uint8_t byte) {
    if (rb_is_full(rb)) {
        return false; // Overflow protection
    }
    rb->buffer[rb->head & RING_BUF_MASK] = byte;
    rb->head++;
    return true;
}

bool rb_pop(RingBuffer_t *rb, uint8_t *out_byte) {
    if (rb_is_empty(rb)) {
        return false; // Underflow protection
    }
    *out_byte = rb->buffer[rb->tail & RING_BUF_MASK];
    rb->tail++;
    return true;
}
