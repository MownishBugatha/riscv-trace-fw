/**
 * @file uart_logger.c
 * @brief Minimal UART logger for QEMU virt (no libc)
 */

#include "uart_logger.h"

/* QEMU virt machine UART0 (NS16550) */
#define UART0_BASE 0x10000000UL

#define UART_THR   0x00  /* Transmit Holding Register */
#define UART_LSR   0x05  /* Line Status Register */

#define LSR_TX_IDLE (1 << 5)

/* ------------------------------------------------------------ */
/* Low-level UART Access */
/* ------------------------------------------------------------ */

static inline void uart_write_reg(uint32_t offset, uint8_t value)
{
    volatile uint8_t *reg = (uint8_t *)(UART0_BASE + offset);
    *reg = value;
}

static inline uint8_t uart_read_reg(uint32_t offset)
{
    volatile uint8_t *reg = (uint8_t *)(UART0_BASE + offset);
    return *reg;
}

static void uart_putc(char c)
{
    /* Wait until TX FIFO ready */
    while ((uart_read_reg(UART_LSR) & LSR_TX_IDLE) == 0)
        ;

    uart_write_reg(UART_THR, (uint8_t)c);
}

static void uart_print(const char *s)
{
    while (*s)
        uart_putc(*s++);
}

/* ------------------------------------------------------------ */
/* Minimal Unsigned Integer Print */
/* ------------------------------------------------------------ */

static void uart_print_uint(uint32_t val)
{
    char buf[16];
    int i = 0;

    if (val == 0)
    {
        uart_putc('0');
        return;
    }

    while (val > 0)
    {
        buf[i++] = '0' + (val % 10);
        val /= 10;
    }

    while (i--)
        uart_putc(buf[i]);
}

/* ------------------------------------------------------------ */
/* Public Logger API */
/* ------------------------------------------------------------ */

void uart_init(void)
{
    uart_print("\n[BOOT] UART Online\n");
}

void uart_log_info(const char *msg)
{
    uart_print("[INFO] ");
    uart_print(msg);
    uart_print("\n");
}

/**
 * @brief Emit trace packet in CSV-style format:
 *        [TRACE] ts,eid,tid,payload
 */
void uart_log_trace(uint32_t ts,
                    uint16_t eid,
                    uint16_t tid,
                    uint32_t payload)
{
    uart_print("[TRACE] ");

    uart_print_uint(ts);
    uart_putc(',');

    uart_print_uint(eid);
    uart_putc(',');

    uart_print_uint(tid);
    uart_putc(',');

    uart_print_uint(payload);

    uart_print("\n");
}
