#include "uart_logger.h"
#include "trace.h"
#include "rtos_lite.h"

int main(void)
{
    uart_init();
    trace_buffer_init();

    uart_log_info("Trace Framework Booting");

    rtos_start();

    while (1)
    {
        rtos_task_switch(1);
        TRACE_EVENT(0x20, 0xDEADBEEF);

        trace_flush_uart();
    }
}
