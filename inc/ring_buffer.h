#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

// Power-of-2 size allows fast bitwise AND wrap-around (& RING_BUF_MASK) instead of slow modulo (%)
#define RING_BUF_SIZE 8U
#define RING_BUF_MASK (RING_BUF_SIZE - 1U)

_Static_assert((RING_BUF_SIZE & (RING_BUF_SIZE - 1U)) == 0U, "RING_BUF_SIZE must be a power of 2");

typedef struct {
    uint8_t           buffer[RING_BUF_SIZE];
    volatile uint32_t head; // Written exclusively by Producer (e.g., UART RX ISR)
    volatile uint32_t tail; // Written exclusively by Consumer (e.g., Main Loop)
} RingBuffer_t;

void     rb_init(RingBuffer_t *rb);
bool     rb_is_empty(const RingBuffer_t *rb);
bool     rb_is_full(const RingBuffer_t *rb);
uint32_t rb_count(const RingBuffer_t *rb);
bool     rb_push(RingBuffer_t *rb, uint8_t byte);
bool     rb_pop(RingBuffer_t *rb, uint8_t *out_byte);

#endif // RING_BUFFER_H
