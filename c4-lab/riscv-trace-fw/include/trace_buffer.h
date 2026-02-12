#pragma once
#include "trace_packet.h"

#define TRACE_BUFFER_SIZE 256

typedef struct
{
    trace_packet_t buffer[TRACE_BUFFER_SIZE];
    volatile uint32_t head;
    volatile uint32_t tail;

} trace_ring_t;

void trace_buffer_init(void);
void trace_buffer_push(trace_packet_t *pkt);
int  trace_buffer_pop(trace_packet_t *pkt);
