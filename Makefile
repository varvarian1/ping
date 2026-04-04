CC = gcc

PREFIX ?= /usr/local
BINDIR = $(PREFIX)/bin
TARGET = vping
CFLAGS = -Wall -Wextra -O2

SRCS = src/main.c src/ping.c src/cli_parser.c
OBJS := $(SRCS:.c=.o)

all: $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

install: $(TARGET)
	install -D $(TARGET) $(BINDIR)/$(TARGET)

uninstall:
	rm -f $(BINDIR)/$(TARGET)

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all install uninstall clean
