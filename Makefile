CC = gcc
CFLAGS = -fPIC -Wall -Wextra -I./include -g
LDFLAGS = -shared

TARGET_LIB = libeos_mock.so
TARGET_SAMPLE = local_testbench

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

all: $(TARGET_LIB) $(TARGET_SAMPLE)

$(TARGET_LIB): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

$(TARGET_SAMPLE): samples/local_testbench.c $(TARGET_LIB)
	$(CC) $(CFLAGS) -o $@ $< -L. -leos_mock -Wl,-rpath,.

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o $(TARGET_LIB) $(TARGET_SAMPLE)

.PHONY: all clean
