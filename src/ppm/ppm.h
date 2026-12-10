#pragma once
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#define WIDTH 640
#define HEIGHT 480
#define RGB_SIZE 3
#define MAX_PPM_HEADER_SIZE 32

typedef struct RGB {
  unsigned char r;
  unsigned char g;
  unsigned char b;
} RGB;

bool create_ppm_file(const unsigned char* image, const char* filename);
