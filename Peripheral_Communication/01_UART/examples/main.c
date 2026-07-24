/**
 * Demo: two UARTs linked like a real TX↔RX cable.
 * HOST encodes 8N1 frames; DEVICE decodes them into bytes.
 */
#include "uart.h"

#include <stdio.h>

int main(void)
{
    uart_t host;
    uart_t device;

    uart_init(&host, 115200u);
    uart_init(&device, 115200u);
    uart_link(&host, &device);

    const char *msg = "Hello UART";
    printf("HOST TX: \"%s\"\n", msg);

    if (uart_write(&host, msg) != 0) {
        printf("TX failed (baud mismatch or no link)\n");
        return 1;
    }

    printf("DEVICE RX (%u bytes): \"", (unsigned)uart_available(&device));
    uint8_t b;
    while (uart_read_byte(&device, &b) == 1) {
        putchar((char)b);
    }
    printf("\"\n");

    return 0;
}
