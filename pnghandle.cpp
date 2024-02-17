#include "pnghandle.h"

png_struct* png_ptr;
png_info* info_ptr;
int color_type,bit_depth;

int pnginit(char* file){
	FILE *fp  = fopen(file,"rb");
	if(!fp){
		return 1;
	}

	unsigned char sig[8];
	fread(sig, 1 , 8,fp);
	bool is_png = !png_sig_cmp(sig,0,8);
	if(!is_png){
		return 2;
	}

	png_ptr = png_create_read_struct(PNG_LIBPNG_VER_STRING,
												 NULL,NULL,NULL);
	if(!png_ptr){
		return 3;
	}

	info_ptr = png_create_info_struct(png_ptr);
	if(!info_ptr){
		png_destroy_read_struct(&png_ptr, NULL,NULL);
		return 4;
	}

	png_info* end_info = png_create_info_struct(png_ptr);
	if(!end_info){
		png_destroy_read_struct(&png_ptr, &info_ptr,NULL);
		return 5;
	}

	png_init_io(png_ptr, fp);
	png_set_sig_bytes(png_ptr, 8);
	png_read_info(png_ptr,info_ptr);

	unsigned int width,height;
	png_get_IHDR(png_ptr, info_ptr,&width,&height,&bit_depth,&color_type,
				 NULL,NULL,NULL);
	if(width!=SCREEN_WIDTH|| height!=SCREEN_HEIGHT){
		return 6;
	}
	return 0;
}

unsigned char* read_image(int *Channels,unsigned long *RowBytes){
	unsigned int i,rowbytes;
	unsigned char** row_ptrs = NULL;

	if(setjmp(png_jmpbuf(png_ptr))){
		png_destroy_read_struct(&png_ptr, &info_ptr,NULL);
		return NULL;
	}

	if(color_type==PNG_COLOR_TYPE_PALETTE){
		png_set_expand(png_ptr);
	}
	if(color_type==PNG_COLOR_TYPE_GRAY && bit_depth<8){
		png_set_expand(png_ptr);
	}
	if(png_get_valid(png_ptr,info_ptr,PNG_INFO_tRNS)){
		png_set_expand(png_ptr);
	}
	if(bit_depth==16){
		png_set_strip_16(png_ptr);
	}
	if(color_type==PNG_COLOR_TYPE_GRAY || color_type==PNG_COLOR_TYPE_GA){
		png_set_gray_to_rgb(png_ptr);
	}

	png_read_update_info(png_ptr,info_ptr);
    *RowBytes = rowbytes = png_get_rowbytes(png_ptr, info_ptr);
    *Channels = (int)png_get_channels(png_ptr, info_ptr);

	unsigned char* image_data=NULL;
    if ((image_data = (unsigned char*)malloc(rowbytes*SCREEN_HEIGHT)) == NULL) {
        png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
        return NULL;
    }

    if ((row_ptrs = (png_byte**)malloc(SCREEN_HEIGHT*sizeof(png_bytep))) == NULL) {
        png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
        free(image_data);
        image_data = NULL;
        return NULL;
    }
    std::cerr<< "readpng_get_image:  channels = " << *Channels <<" , rowbytes = "<< rowbytes <<", height = " << SCREEN_HEIGHT<< std::endl;
	for (i=0;i<SCREEN_HEIGHT;++i){
		row_ptrs[i] = image_data+ i*rowbytes;
	}
	png_read_image(png_ptr, row_ptrs);
	free(row_ptrs);
	row_ptrs=NULL;
	png_read_end(png_ptr,NULL);
	return image_data;
}

void readpng_cleanup() {
    if (png_ptr && info_ptr) {
        png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
        png_ptr = NULL;
        info_ptr = NULL;
    }
}
