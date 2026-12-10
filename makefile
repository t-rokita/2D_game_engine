CC = gcc
CFILES = src/main.c src/ppm/ppm.c
CFLAGS = -ggdb -g -std=c18 -pedantic -Wall -Wextra -Werror
DEBUG_FLAGS = -fsanitize=address -static-libasan

all: src/main.c src/ppm/ppm.c
	$(CC) $(CFLAGS) $(CFILES)

test: src/main.c src/ppm/ppm.c
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) $(CFILES)
