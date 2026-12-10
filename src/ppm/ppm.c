#include "ppm.h"
#include <stdio.h>
#include <string.h>

bool write_header(FILE* file) {
  char header[MAX_PPM_HEADER_SIZE];
  int ret_sprint = snprintf(header, MAX_PPM_HEADER_SIZE,"P6\n%d %d\r\n255\n", WIDTH, HEIGHT);
  if(ret_sprint < 0) {
    fprintf(stderr, "Incorrect size of header\n");
    return false;
  } 
  size_t ret = fwrite(header, sizeof(unsigned char), strlen(header), file);
  if(ret != strlen(header)) {
    fprintf(stderr, "Header hasn't been written fully\n");
    return false;
  }
  return true;
}

static FILE* prepare_ppm_file(const char* filename) {
  FILE* file;
  file = fopen(filename, "wb");
  if(file == NULL) {
    fprintf(stderr, "Cannot open the file\n");
    return NULL;
  }
  return file;
}

static bool write_data(FILE* file, const unsigned char* image) {
  size_t ret = fwrite(image, sizeof(unsigned char), WIDTH * HEIGHT * RGB_SIZE, file);
  if(ret != WIDTH * HEIGHT * RGB_SIZE) {
    fprintf(stderr, "Incorrect size of written data\n");
    return false;
  }
  return true;
}

bool create_ppm_file(const unsigned char *image, const char* filename) {
  FILE * file = prepare_ppm_file(filename);
  if(file == NULL) {
    return false;
  }
  if (write_header(file) == false) {
    fclose(file);
    return false;
  }
  if (write_data(file, image) == false) {
    fclose(file);
    return false;
  }
  int ret = fclose(file);
  if(ret != 0) {
    fprintf(stderr, "Cannot close ppm file\n");
    return false;
  }
  return true;
}
