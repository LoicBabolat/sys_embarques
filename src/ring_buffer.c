#include "main.h"
#include "ring_buffer.h"

void ring_init(ring_t *r)
{
    r->head = 0;
    r->tail = 0;
}

bool_t ring_empty(ring_t *r)
{
    return (r->head == r->tail);
}

bool_t ring_full(ring_t *r)
{
    uint32_t next = (r->head + 1) % MAX_CHARS;
    return (next == r->tail);
}

void ring_put(ring_t *r, uint8_t bits)
{
    uint32_t next = (r->head + 1) % MAX_CHARS;
    r->buffer[r->head] = bits;
    r->head = next;
}

uint8_t ring_get(ring_t *r)
{
    uint8_t bits;
    uint32_t next = (r->tail + 1) % MAX_CHARS;
    bits = r->buffer[r->tail];
    r->tail = next;
    return bits;
}