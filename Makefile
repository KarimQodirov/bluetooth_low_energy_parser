CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -Iinclude -Iinclude/ble -Itools/inspector

TARGET = ble_parser

SRC_LIB = src/ble_parser.c
SRC_INSP = tools/inspector/ble_inspector.c
SRC_EX = examples/main.c

OBJS = ble_parser.o ble_inspector.o main.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

ble_parser.o: $(SRC_LIB)
	$(CC) $(CFLAGS) -c $(SRC_LIB) -o ble_parser.o

ble_inspector.o: $(SRC_INSP)
	$(CC) $(CFLAGS) -c $(SRC_INSP) -o ble_inspector.o

main.o: $(SRC_EX)
	$(CC) $(CFLAGS) -c $(SRC_EX) -o main.o

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f *.o $(TARGET)

.PHONY: all run clean