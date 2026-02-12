/**
 * @file trace_buffer.c
 * @brief Lock-free trace ring buffer (pure baremetal)
 */

#include "trace_buffer.h"

/* Dedicated trace buffer section */
__attribute__((section(".trace_buffer")))
static trace_ring_t g_trace_ring;

void trace_buffer_init(void)
{
    g_trace_ring.head = 0;
    g_trace_ring.tail = 0;
}

/**
 * @brief Push trace packet into ring buffer
 *        (No memcpy, no libc)
 */
void trace_buffer_push(trace_packet_t *pkt)
{
    uint32_t next = (g_trace_ring.head + 1) % TRACE_BUFFER_SIZE;

    /* Drop packet if full */
    if (next == g_trace_ring.tail)
        return;

    /* Manual copy (avoids memcpy) */
    g_trace_ring.buffer[g_trace_ring.head].timestamp = pkt->timestamp;
    g_trace_ring.buffer[g_trace_ring.head].event_id  = pkt->event_id;
    g_trace_ring.buffer[g_trace_ring.head].task_id   = pkt->task_id;
    g_trace_ring.buffer[g_trace_ring.head].payload   = pkt->payload;
    g_trace_ring.buffer[g_trace_ring.head].crc       = pkt->crc;

    g_trace_ring.head = next;
}

/**
 * @brief Pop trace packet from ring buffer
 */
int trace_buffer_pop(trace_packet_t *pkt)
{
    if (g_trace_ring.tail == g_trace_ring.head)
        return 0;

    /* Manual copy out */
    pkt->timestamp = g_trace_ring.buffer[g_trace_ring.tail].timestamp;
    pkt->event_id  = g_trace_ring.buffer[g_trace_ring.tail].event_id;
    pkt->task_id   = g_trace_ring.buffer[g_trace_ring.tail].task_id;
    pkt->payload   = g_trace_ring.buffer[g_trace_ring.tail].payload;
    pkt->crc       = g_trace_ring.buffer[g_trace_ring.tail].crc;

    g_trace_ring.tail = (g_trace_ring.tail + 1) % TRACE_BUFFER_SIZE;
    return 1;
}
