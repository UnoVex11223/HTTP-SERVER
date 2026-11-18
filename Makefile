CC = gcc
CFLAGS = -std=c11 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -g -Iinclude -fsanitize=address, undefined
LDFLAGS = -fsanitize=address,undefined

.PHONY: all clean

all: httpd

httpd: build/main.o
	$(CC) $(LDFLAGS) -o httpd build/main.o

build/main.o: src/main.c
	mkdir -p build
	$(CC) $(CFLAGS) -c src/main.c -o build/main.o

clean:
	rm -rf build httpd
