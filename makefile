all: src/main.c src/ppm.c
	gcc -ggdb -g -std=c18 -pedantic -Wall -Wextra src/main.c src/ppm.c
