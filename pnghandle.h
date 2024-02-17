#ifndef PNGHANDLE_H_
#define PNGHANDLE_H_
#include <png.h>
#include <pngconf.h>
#include <cstdlib>
#include "globals.h"
#include <iostream>


extern png_struct* png_ptr;
extern png_info* info_ptr;
extern int color_type,bit_depth;

int pnginit(char* file);
unsigned char* read_image(int *Channels,unsigned long *RowBytes);
void readpng_cleanup();

#endif // PNGHANDLE_H_
