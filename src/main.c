#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

#include "ppm/ppm.h"

#define UNUSED(x) (void)x

#define GRADIENT_CHANGE 0.99

size_t get_pixel_offset(const size_t x, const size_t y) {
  return (y * WIDTH + x) * RGB_SIZE;
}

void set_pixel(unsigned char* image, const size_t offset,  const RGB *rgb) {
  image[offset] = rgb->r;
  image[offset + 1] = rgb->g;
  image[offset + 2] = rgb->b;
}

void fill_image(unsigned char *image, 
                const uint32_t width, 
                const uint32_t heigt, 
                const RGB *rgb) 
{
  for(size_t i = 0; i <= (width * heigt * RGB_SIZE) - RGB_SIZE; i+= RGB_SIZE) {
    set_pixel(image, i, rgb);
  }
}

RGB get_gradient_color(const RGB *start, const RGB *end, const float gradient) {
  return (RGB) {
    .r = start->r + gradient * (end->r - start->r),
    .g = start->g + gradient * (end->g - start->g),
    .b = start->b + gradient * (end->b - start->b),
  };
}

//void generate_horizontal_gradient(unsigned char* image, size_t height, RGB *start_color, RGB *end_color, float gradient) {
//  RGB color = get_gradient_color(start_color, end_color, gradient);
//  for(size_t i = 0; i < WIDTH / 2; i++) {
//    set_pixel(image, get_pixel_offset(height, i), &color);
//  }
//}

int main(void)  {
  static_assert(WIDTH >= 0 || HEIGHT >= 0, "Dimension cannot be zero or less");

  unsigned char *image = (unsigned char*)malloc(WIDTH * HEIGHT * RGB_SIZE);
  if(image == NULL) {
    fprintf(stderr, "Cannot allocated image memory");
    return 1;
  }
  memset(image, 0, WIDTH * HEIGHT * RGB_SIZE * sizeof(unsigned char));
  RGB start_color =  {
    .r = 0,
    .g = 0,
    .b = 255,
  };
  RGB end_color = {
    .r = 0,
    .g = 255,
    .b = 0,
  };
  UNUSED(end_color);
  fill_image(image, WIDTH, HEIGHT, &start_color);
  //generate_horizontal_gradient(image, HEIGHT/2, &start_color, &end_color, GRADIENT_CHANGE);
  if(create_ppm_file(image, "test.ppm") == false) {
    fprintf(stderr, "Cannot create ppm file");
    free(image);
    return 1;
  };
  free(image);
  return 0;
}
