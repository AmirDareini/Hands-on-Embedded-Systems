#include "uart.h"

#include <string.h>

/* One 8N1 frame = 10 bits */
#define UART_FRAME_BITS 10

static void uart_deliver_frame(uart_t *rx, const uint8_t bits[UART_FRAME_BITS])
{
    /* Expect start=0, stop=1 */
    if (bits[0] != 0u || bits[9] != 1u) {
        return; /* framing error — drop */
    }

    uint8_t byte = 0u;
    for (int i = 0; i < 8; i++) {
        if (bits[1 + i] != 0u) {
            byte |= (uint8_t)(1u << i); /* LSB first */
        }
    }

    if (rx->rx_len < UART_RX_CAPACITY) {
        rx->rx_buf[rx->rx_len++] = byte;
    }
}

void uart_init(uart_t *u, uint32_t baud)
{
    memset(u, 0, sizeof(*u));
    u->baud = baud;
}

void uart_link(uart_t *a, uart_t *b)
{
    a->peer = b;
    b->peer = a;
}

int uart_write_byte(uart_t *u, uint8_t byte)
{
    uint8_t bits[UART_FRAME_BITS];

    bits[0] = 0u; /* START */
    for (int i = 0; i < 8; i++) {
        bits[1 + i] = (uint8_t)((byte >> i) & 1u);
    }
    bits[9] = 1u; /* STOP */

    if (u->peer == NULL) {
        return -1;
    }

    /* Same baud required for a valid decode (teaching rule). */
    if (u->baud != u->peer->baud) {
        return -2;
    }

    uart_deliver_frame(u->peer, bits);
    return 0;
}

int uart_write(uart_t *u, const char *s)
{
    if (s == NULL) {
        return -1;
    }
    for (; *s != '\0'; s++) {
        int rc = uart_write_byte(u, (uint8_t)*s);
        if (rc != 0) {
            return rc;
        }
    }
    return 0;
}

int uart_read_byte(uart_t *u, uint8_t *out)
{
    if (u->rx_len == 0u) {
        return 0;
    }
    *out = u->rx_buf[0];
    memmove(&u->rx_buf[0], &u->rx_buf[1], u->rx_len - 1u);
    u->rx_len--;
    return 1;
}

size_t uart_available(const uart_t *u)
{
    return u->rx_len;
}
