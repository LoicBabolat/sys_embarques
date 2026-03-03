#ifndef RING_BUFFER_H_
#define RING_BUFFER_H_

#define MAX_CHARS 512

typedef struct {
    volatile uint32_t head;
    volatile uint32_t tail;
    volatile uint8_t  buffer[MAX_CHARS];
} ring_t;

void    ring_init (ring_t *r);
bool_t  ring_empty(ring_t *r);
bool_t  ring_full (ring_t *r);
void    ring_put  (ring_t *r, uint8_t bits);
uint8_t ring_get  (ring_t *r);

#endif /* RING_BUFFER_H_ */