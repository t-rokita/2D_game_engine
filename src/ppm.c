#include "ppm.h"
#include <string.h>

void write_header(FILE* file) {
  char header[MAX_PPM_HEADER_SIZE];
  snprintf(header, MAX_PPM_HEADER_SIZE,"P6\n%d %d\r\n255\n", WIDTH, HEIGHT);
  size_t ret = fwrite(header, sizeof(unsigned char), strlen(header), file);
  if(ret <= 0) {
    fprintf(stderr, "Cannot write bytes into file");
    exit(1);
  }
}

FILE* prepare_ppm_file(void) {
  FILE* file;
  file = fopen("test.ppm", "w");
  if(file == NULL) {
    fprintf(stderr, "Cannot open the file");
    exit(1);
  }
  else {
    return file;
  }
}

void write_data(FILE* file, unsigned char* image) {
  fseek(file, 0, SEEK_END);
  size_t ret = fwrite(image, sizeof(unsigned char), WIDTH * HEIGHT * RGB_SIZE, file);
  if(ret <= 0) {
    fprintf(stderr, "Cannot write bytes into file");
    exit(1);
  }
}

void create_ppm_file(unsigned char *image) {
  FILE * file = prepare_ppm_file();
  write_header(file);
  write_data(file, image);
  fclose(file);
}
