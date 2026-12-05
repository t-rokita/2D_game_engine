#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "ppm.h"

#define UNUSED(x) (void)x

#define GRADIENT_CHANGE 0.99

size_t get_pixel_offset(size_t x, size_t y) {
  return (y * WIDTH + x) * RGB_SIZE;
}

void set_pixel(unsigned char* image, size_t offset, RGB *rgb) {
  image[offset] = rgb->r;
  image[offset + 1] = rgb->g;
  image[offset + 2] = rgb->b;
}

void fill_image(unsigned char *image, 
                      uint32_t width, 
                      uint32_t heigt, 
                      RGB *rgb) 
{
  for(size_t i = 0; i < (width * heigt * RGB_SIZE) - RGB_SIZE; i+= RGB_SIZE) {
    image[i] = rgb->r;
    image[i + 1] = rgb->g;
    image[i + 2] = rgb->b;
  }
}

RGB get_gradient_color(RGB *start, RGB *end, float gradient) {
  RGB new_color;
  new_color.r = start->r + gradient * (end->r - start->r);
  new_color.g = start->g + gradient * (end->g - start->g);
  new_color.b = start->b + gradient * (end->b - start->b);
  return new_color;
}

void generate_horizontal_gradient(unsigned char* image, size_t height, RGB *start_color, RGB *end_color) {
  float gradient_value = 0;
  RGB color = get_gradient_color(start_color, end_color, gradient_value);
  for(size_t i = 0; i < WIDTH; i++) {
    set_pixel(image, get_pixel_offset(height, i), &color);
    gradient_value += GRADIENT_CHANGE; 
  }
}

int main(void)  {
  unsigned char *image = (unsigned char*)malloc(WIDTH * HEIGHT * RGB_SIZE);
  memset(image, 0, WIDTH * HEIGHT * RGB_SIZE * sizeof(unsigned char));
  RGB rgb = {
    .r = 0,
    .g = 0,
    .b = 0,
  };
  UNUSED(rgb);
  RGB start_color =  {
    .r = 0,
    .g = 0,
    .b = 0,
  };
  RGB end_color = {
    .r = 255,
    .g = 0,
    .b = 0,
  };
  generate_horizontal_gradient(image, HEIGHT/2, &start_color, &end_color);
  create_ppm_file(image);
  free(image);
  return 0;
}
