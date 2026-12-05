#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "ppm.h"

#define UNUSED(x) (void)x

#define GRADIENT_CHANGE 0.05


void set_pixel(unsigned char* image, size_t x, size_t y, RGB *rgb) {
  const size_t index = y * WIDTH + x;
  image[index] = (int)rgb->r;
  image[index + 1] = (int)rgb->g;
  image[index + 2] = (int)rgb->b;
}

void fill_image(unsigned char *image, 
                      uint32_t width, 
                      uint32_t heigt, 
                      RGB *rgb) 
{
  for(size_t i = 0; i <= width * heigt * RGB_SIZE; i+= RGB_SIZE) {
    image[i] = (int)rgb->r;
    image[i + 1] = (int)rgb->g;
    image[i + 2] = (int)rgb->b;
  }
}

RGB get_gradient_color(RGB *start, RGB *end, float gradient) {
  RGB new_color;
  new_color.r = start->r + gradient * (end->r - start->r);
  new_color.g = start->g + gradient * (end->g - start->g);
  new_color.b = start->b + gradient * (end->b - start->b);
  return new_color;
}

void generate_horizontal_gradient(unsigned char* image, size_t height, size_t width, RGB *start_color, RGB *end_color) {
  float gradient_value = 0;
  for(size_t i = 0; i < width; i++) {
    RGB color = get_gradient_color(start_color, end_color, gradient_value);
    set_pixel(image, width, i, &color);
    gradient_value += GRADIENT_CHANGE; 
  }
}

int main(void)  {
  unsigned char *image = (unsigned char*)malloc(WIDTH * HEIGHT * RGB_SIZE);
  RGB rgb = {
    .r = 0,
    .g = 0,
    .b = 0,
  };
  UNUSED(rgb);
  RGB start_color =  {
    .r = 255,
    .g = 0,
    .b = 0,
  };
  RGB end_color = {
    .r = 0,
    .g = 0,
    .b = 255,
  };
  //fill_image(image, WIDTH, HEIGHT, &rgb);
  for(size_t i = 0; i < 5; i++) {
      generate_horizontal_gradient(image, 10 * i, WIDTH, &start_color, &end_color);
  }
  create_ppm_file(image);
  free(image);
  return 0;
}
