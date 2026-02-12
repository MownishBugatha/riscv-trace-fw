#pragma once
#include <stdint.h>

#include "trace_buffer.h"

static inline uint32_t trace_get_timestamp(void)
{
    uint32_t cycles;
    asm volatile("csrr %0, mcycle" : "=r"(cycles));
    return cycles;
}

#define TRACE_EVENT(ID, PAYLOAD) \
    trace_emit((ID), (PAYLOAD))

void trace_emit(uint16_t event_id, uint32_t payload);
void trace_flush_uart(void);
void trace_set_task(uint16_t tid);
