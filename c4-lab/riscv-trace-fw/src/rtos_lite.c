#include "rtos_lite.h"
#include "trace.h"

extern void trace_set_task(uint16_t tid);

void rtos_task_switch(uint16_t next_task)
{
    trace_set_task(next_task);
    TRACE_EVENT(0x10, next_task);
}

void rtos_start(void)
{
    TRACE_EVENT(0x01, 0);
}
