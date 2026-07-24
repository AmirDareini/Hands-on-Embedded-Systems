/**
 * Simple UART driver — real 8N1 framing (not a story).
 *
 * Encodes each byte to: START(0) + 8 data bits (LSB first) + STOP(1)
 * Decodes the same bit stream back to bytes.
 * Two UARTs can be linked: TX of one feeds RX of the other.
 */
#ifndef UART_H
#define UART_H

#include <stddef.h>
#include <stdint.h>

#define UART_RX_CAPACITY 64

typedef struct uart uart_t;

struct uart {
    uint32_t baud;
    uint8_t  rx_buf[UART_RX_CAPACITY];
    size_t   rx_len;
    uart_t  *peer; /* other end of the wire, or NULL */
};

void uart_init(uart_t *u, uint32_t baud);
void uart_link(uart_t *a, uart_t *b);

/* Send one byte: build an 8N1 frame and deliver bits to the peer. */
int  uart_write_byte(uart_t *u, uint8_t byte);

/* Send a string (no null terminator on the wire). */
int  uart_write(uart_t *u, const char *s);

/* Non-blocking read of one received byte. Returns 1 on success, 0 if empty. */
int  uart_read_byte(uart_t *u, uint8_t *out);

/* How many bytes are waiting in the RX buffer. */
size_t uart_available(const uart_t *u);

#endif
