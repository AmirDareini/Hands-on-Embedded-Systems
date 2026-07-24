CC     ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -O2
TARGET := uart_demo
SRCS   := main.c uart.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRCS) uart.h
	$(CC) $(CFLAGS) -o $@ $(SRCS)

clean:
	rm -f $(TARGET) $(TARGET).exe
