#include "trace.h"
#include "uart_logger.h"

static uint16_t g_current_task = 0;

static uint16_t trace_crc16(trace_packet_t *pkt)
{
    return (pkt->event_id ^ pkt->task_id ^ pkt->payload);
}

void trace_emit(uint16_t event_id, uint32_t payload)
{
    trace_packet_t pkt;

    pkt.timestamp = trace_get_timestamp();
    pkt.event_id  = event_id;
    pkt.task_id   = g_current_task;
    pkt.payload   = payload;
    pkt.crc       = trace_crc16(&pkt);

    trace_buffer_push(&pkt);
}

void trace_flush_uart(void)
{
    trace_packet_t pkt;

    while (trace_buffer_pop(&pkt))
    {
        uart_log_trace(pkt.timestamp,
                       pkt.event_id,
                       pkt.task_id,
                       pkt.payload);
    }
}
void trace_set_task(uint16_t tid)
{
    g_current_task = tid;
}