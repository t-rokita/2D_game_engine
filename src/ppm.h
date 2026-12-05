#pragma once
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>

#define WIDTH 640
#define HEIGHT 480
#define RGB_SIZE 3
#define MAX_PPM_HEADER_SIZE 32

typedef struct RGB {
  unsigned char r;
  unsigned char g;
  unsigned char b;
} RGB;

void create_ppm_file(unsigned char* image);
void write_header(FILE* file);
FILE* prepare_ppm_file(void);
void write_data(FILE* file, unsigned char* image);
