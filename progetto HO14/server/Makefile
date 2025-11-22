CC = gcc
CFLAGS = -g -Wall
TARGET = programma
OBJS = main.o operazioni.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $<

check:
	@echo "\n=== Simboli file1.o ==="
	nm operazioni.o
	@echo "\n=== Simboli main.o ==="
	nm main.o

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean check