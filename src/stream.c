#include "main.h"
#include "stream.h"

/* No hardware dependency — the stream only knows about ring buffers */

#define MAX_STREAMS 4

typedef struct {
    ring_t *ring;
    void  (*read_listener)(void *);   /* called when ring has data to read  */
    void   *read_cookie;
    void  (*write_listener)(void *);  /* called when ring has room to write */
    void   *write_cookie;
    bool_t  open;
} stream_t;

static stream_t streams[MAX_STREAMS];

int stream_open(ring_t *ring)
{
    for (int i = 0; i < MAX_STREAMS; i++) {
        if (!streams[i].open) {
            streams[i].ring           = ring;
            streams[i].read_listener  = NULL;
            streams[i].read_cookie    = NULL;
            streams[i].write_listener = NULL;
            streams[i].write_cookie   = NULL;
            streams[i].open           = TRUE;
            return i;
        }
    }
    return -1;
}

void stream_set_read_listener(int stream, void (*listener)(void *), void *cookie)
{
    if (stream < 0 || stream >= MAX_STREAMS || !streams[stream].open)
        return;
    streams[stream].read_listener = listener;
    streams[stream].read_cookie   = cookie;
}

int stream_read(int stream, uint8_t *buffer, size_t length)
{
    if (stream < 0 || stream >= MAX_STREAMS || !streams[stream].open)
        return -1;
    ring_t *r = streams[stream].ring;
    size_t n = 0;
    while (n < length && !ring_empty(r))
        buffer[n++] = ring_get(r);
    return (int)n;
}

int stream_write(int stream, uint8_t *buffer, size_t length)
{
    if (stream < 0 || stream >= MAX_STREAMS || !streams[stream].open)
        return -1;
    ring_t *r = streams[stream].ring;
    size_t n = 0;
    while (n < length && !ring_full(r))
        ring_put(r, buffer[n++]);
    return (int)n;
}

void stream_set_write_listener(int stream, void (*listener)(void *), void *cookie)
{
    if (stream < 0 || stream >= MAX_STREAMS || !streams[stream].open)
        return;
    streams[stream].write_listener = listener;
    streams[stream].write_cookie   = cookie;
}

void stream_dispatch(int stream)
{
    if (stream < 0 || stream >= MAX_STREAMS || !streams[stream].open)
        return;
    stream_t *s = &streams[stream];
    if (s->read_listener  != NULL && !ring_empty(s->ring))
        s->read_listener(s->read_cookie);
    if (s->write_listener != NULL && !ring_full(s->ring))
        s->write_listener(s->write_cookie);
}
