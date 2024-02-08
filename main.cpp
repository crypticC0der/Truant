#include <algorithm>
#include <bits/chrono.h>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <cstdlib>
#include "shader.h"
#include "CAParse.h"
#include <list>
#include <png.h>
#include <pngconf.h>
#include <sstream>

const unsigned int SCREEN_WIDTH = 1920;
const unsigned int SCREEN_HEIGHT = 1080;

const unsigned short OPENGL_MAJOR_VERSION = 4;
const unsigned short OPENGL_MINOR_VERSION = 6;

bool vSync = false;

float vertices[] =
{
	-1.0f, -1.0f , 0.0f, 0.0f, 0.0f,
	-1.0f,  1.0f , 0.0f, 0.0f, 1.0f,
	 1.0f,  1.0f , 0.0f, 1.0f, 1.0f,
	 1.0f, -1.0f , 0.0f, 1.0f, 0.0f,
};

uint indices[] =
{
	0, 2, 1,
	0, 3, 2
};


void errorHandle(){
	GLenum error;
	while ((error = glGetError()) != GL_NO_ERROR) {
		// Handle or log the error
		switch (error) {
			case GL_INVALID_ENUM:
				std::cerr << "OpenGL Error: GL_INVALID_ENUM" << std::endl;
				break;
			case GL_INVALID_VALUE:
				std::cerr << "OpenGL Error: GL_INVALID_VALUE" << std::endl;
				break;
			// Add more cases as needed
			default:
				std::cerr << "OpenGL Error: " << error << std::endl;
				break;
		}
	}

}

png_struct* png_ptr;
png_info* info_ptr;
int bit_depth, color_type;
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

int frame;
float dtime;
uint inputTex,screenTex;
bool paused=false;
bool fps=false;
float camera[3]{0.0f,0.0f,4};
float spdMul=0.2f;
std::list<int> keysHeld;

void updateHeldKeys(){
	float spd = spdMul*dtime/sqrt(camera[2]);
	for(auto key : keysHeld){
		switch(key){
			//up down
			case GLFW_KEY_W:
				camera[1]+=spd*1.7f;
				break;
			case GLFW_KEY_S:
				camera[1]-=spd*1.7f;
				break;
			//left right
			case GLFW_KEY_A:
				camera[0]-=spd;
				break;
			case GLFW_KEY_D:
				camera[0]+=spd;
				break;
			//zoom
			case GLFW_KEY_Q:
				camera[2]-=camera[2]*dtime;
				break;
			case GLFW_KEY_E:
				camera[2]+=camera[2]*dtime;
				break;
			case GLFW_KEY_O:
				spdMul-=spdMul*dtime;
				break;
			case GLFW_KEY_P:
				spdMul+=spdMul*dtime;
				break;
		}
	}
	camera[2] = std::max(camera[2],1.0f);
}

void key_callback(GLFWwindow* window, int key, int scancode,int action,int mods){
	if(key==GLFW_KEY_SPACE && action==GLFW_PRESS){
		paused=!paused;
	}else if(key==GLFW_KEY_F && action==GLFW_PRESS){
		fps=!fps;
	}
	if(action==GLFW_PRESS){
		keysHeld.push_back(key);
	}else if(action==GLFW_RELEASE){
		keysHeld.remove(key);
	}
}

void decrementData(float* data){
	auto it = CAListener::used_nums.find((int)(*data));
	if(it!=CAListener::used_nums.end()){
		if(it!=CAListener::used_nums.begin()){
			*data = (float)(*std::prev(it));
		}else{
			*data = (float)(*std::prev(CAListener::used_nums.end()));
		}
	}else{
		*data = (float)(*CAListener::used_nums.end());
	}
}

void incrementData(float* data){
	auto it = CAListener::used_nums.find((int)(*data));
	if(it!=CAListener::used_nums.end()){
		it = std::next(it);
		if(it!=CAListener::used_nums.end()){
			*data = (float)(*it);
		}else{
			*data = (float)(*CAListener::used_nums.begin());
		}
	}else{
		*data = (float)(*CAListener::used_nums.begin());
	}
}

int px{-1},py{-1};
std::list<int> mousePress;
float *tex_data = new float[4*SCREEN_WIDTH*SCREEN_HEIGHT];

void mouse_button_callback(GLFWwindow* window, int button, int action,int mods){
	if(action==GLFW_PRESS){
		mousePress.push_back(button);
	}else if(action==GLFW_RELEASE){
		mousePress.remove(button);
	}

	if(button==GLFW_MOUSE_BUTTON_LEFT || button==GLFW_MOUSE_BUTTON_RIGHT){
		double mpos[] = {0,0};
		glfwGetCursorPos(window, mpos, (mpos+1));
		int x{(int)mpos[0]},y{(int)mpos[1]};
		int width, height;
		glfwGetWindowSize(window, &width, &height);

		y= height-y;

		x= (x-(int)SCREEN_WIDTH/2)/camera[2] + SCREEN_WIDTH/2 + camera[0]*SCREEN_WIDTH;
		y= (y-(int)(SCREEN_HEIGHT)/2)/camera[2] + SCREEN_HEIGHT/2 + camera[1]*SCREEN_HEIGHT;
		x = x% SCREEN_WIDTH;
		y = y% SCREEN_HEIGHT;

		if(px!=x || py!=y){
			px=x;py=y;
			if((frame%2)==1){
				glBindTexture(GL_TEXTURE_2D,screenTex);
			}else{
				glBindTexture(GL_TEXTURE_2D,inputTex);
			}
			if(action==GLFW_PRESS || !paused){
				tex_data = new float[4*SCREEN_WIDTH*SCREEN_HEIGHT];
				glGetTexImage(GL_TEXTURE_2D , 0, GL_RGBA, GL_FLOAT, tex_data);
			}
			switch (button) {
				case GLFW_MOUSE_BUTTON_LEFT:
					incrementData(tex_data + 4*(SCREEN_WIDTH*y + x));
					break;
				case GLFW_MOUSE_BUTTON_RIGHT:
					decrementData(tex_data + 4*(SCREEN_WIDTH*y + x));
					break;
				default:
					*(tex_data + 4*(SCREEN_WIDTH*y + x))=0;
					break;
			}
			glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT,
							GL_RGBA, GL_FLOAT, tex_data);
		}
		if((mousePress.empty() || !paused) && tex_data){
			free(tex_data);
			tex_data=nullptr;
		}
		if(mousePress.empty()){
			px=-1;py=-1;
		}
	}
}

void updateHeldMouse(GLFWwindow* window){
	for(auto key : mousePress){
		mouse_button_callback(window,key,GLFW_REPEAT,0);
	}
}

int main(int argc,char **argv)
{

	char* imageFile;
	char* caFile;
	if(argc>=3){
		caFile = argv[2];
	}else{
		caFile = new char[]{"grammar/fire.ca"};
	}
	if(argc>=2){
		imageFile= argv[1];
	}else{
		imageFile=new char[]{"images/wowg.png"};
	}
	int v = pnginit(imageFile);
	std::cout << v <<std::endl;
	int* ch = new int[1];
	unsigned long* rb = new unsigned long[1];

	unsigned char* img_data =read_image(ch, rb);
	readpng_cleanup();

	// std::cout << *ch << " " << *rb <<std::endl;
	// char* labels = new char[4]{'r','g','b','a'};
	// for(int i=0;i<1920;i++){
	// 	for(int j=0;j<1080;j++){
	// 		for(int k=0;k<*ch;k++){
	// 			std::cout << labels[k] << ": " << (int)*(data+k+4*(j+i*1080))<< "\t";
	// 		}
	// 		std::cout<<std::endl;
	// 	}
	// }

	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, OPENGL_MAJOR_VERSION);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, OPENGL_MINOR_VERSION);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
	glfwWindowHintString(GLFW_X11_CLASS_NAME,"automaton");


	GLFWwindow* window =
		glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, caFile, NULL, NULL);
	glfwMakeContextCurrent(window);
	glfwSwapInterval(vSync);

    // start GLEW extension handler
    glewInit();
	glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
	// glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);


	uint VAO, VBO, EBO;
	glCreateVertexArrays(1, &VAO);
	glCreateBuffers(1, &VBO);
	glCreateBuffers(1, &EBO);

	glNamedBufferData(VBO, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glNamedBufferData(EBO, sizeof(indices), indices, GL_STATIC_DRAW);

	glEnableVertexArrayAttrib(VAO, 0);
	glVertexArrayAttribBinding(VAO, 0, 0);
	glVertexArrayAttribFormat(VAO, 0, 3, GL_FLOAT, GL_FALSE, 0);

	glEnableVertexArrayAttrib(VAO, 1);
	glVertexArrayAttribBinding(VAO, 1, 0);
	glVertexArrayAttribFormat(VAO, 1, 2, GL_FLOAT, GL_FALSE,
							  3 * sizeof(GLfloat));

	glVertexArrayVertexBuffer(VAO, 0, VBO, 0, 5 * sizeof(GLfloat));
	glVertexArrayElementBuffer(VAO, EBO);


	uint* tex=new uint[2];
	glCreateTextures(GL_TEXTURE_2D, 2, tex);
	inputTex=tex[0];
	screenTex=tex[1];
	free(tex);

	glBindTexture(GL_TEXTURE_2D,screenTex);
	glTextureStorage2D(screenTex, 1, GL_RGBA32F, SCREEN_WIDTH, SCREEN_HEIGHT);

	// glTextureParameteri(screenTex, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    // glTextureParameteri(screenTex, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    // glTextureParameteri(screenTex, GL_TEXTURE_WRAP_S, GL_REPEAT);
    // glTextureParameteri(screenTex, GL_TEXTURE_WRAP_T, GL_REPEAT);

	//input tex definition
	float *tex_color_data = new float[4*SCREEN_WIDTH*SCREEN_HEIGHT];

	//TODO: read from image
	int k;
	#define imgidx k + (*ch)*(j+(SCREEN_HEIGHT-(i+1))*SCREEN_WIDTH)
	#define texidx k + 4*(j+i*SCREEN_WIDTH)
	std::cout << 3+4*(SCREEN_WIDTH-1 + (SCREEN_HEIGHT-1)*SCREEN_WIDTH) <<std::endl;
	for(int i=0;i<SCREEN_HEIGHT;i++){
	for(int j=0;j<SCREEN_WIDTH;j++){
		for(k=0;k<*ch;k++){
			tex_color_data[texidx]=(float)*(img_data+imgidx)>0;
		}
		for(;k<4;k++){
			tex_color_data[texidx]=0;

		}
	}
	}

	glBindTexture(GL_TEXTURE_2D,inputTex);
	glTextureStorage2D(inputTex, 1, GL_RGBA32F, SCREEN_WIDTH, SCREEN_HEIGHT);
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT,
					GL_RGBA, GL_FLOAT, tex_color_data);

	free(tex_color_data);

	glTextureParameteri(screenTex, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(screenTex, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTextureParameteri(screenTex, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(screenTex, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTextureParameteri(inputTex, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(inputTex, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTextureParameteri(inputTex, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(inputTex, GL_TEXTURE_WRAP_T, GL_REPEAT);

	//sgader compilation
	errorHandle();
	// ShaderSet shaders = ShaderSet("shaders/compute.glsl","shaders/firef.glsl");
	ShaderSet shaders = ShaderSet(caFile);
	errorHandle();


	frame=0;
	float t;

	glfwSetKeyCallback(window, key_callback);
	glfwSetMouseButtonCallback(window,mouse_button_callback);

	float res[2] = {SCREEN_WIDTH,SCREEN_HEIGHT};
	double mpos[] = {0,0};
	auto t0 = std::chrono::high_resolution_clock::now();
	auto prev = std::chrono::high_resolution_clock::now();
	auto pstep = std::chrono::high_resolution_clock::now();
	int i=0;
	while (!glfwWindowShouldClose(window))
	{
		glfwGetCursorPos(window, mpos, (mpos+1));
		if(mpos[0]>0 && mpos[0]<200){
			shaders.Update(caFile);
			// shaders.Update("shaders/firec.glsl","shaders/firef.glsl");
		}

		auto t1 = std::chrono::high_resolution_clock::now();
		t= std::chrono::duration_cast<std::chrono::nanoseconds>
			(t1-t0).count()/(1e9);
		// std::cout << t << std::endl;
		// std::cout << mpos[0] << ", "<<mpos[1]<<std::endl;


		shaders.useCompute();
		shaders.set1f("time",t,false);
		shaders.set2f("mouse",mpos,false);
		shaders.set2f("resolution",res,false);


		if(!paused){
			if ((frame%2)==0){
				glBindImageTexture(0, inputTex, 0,
								GL_FALSE, 0, GL_READ_ONLY, GL_RGBA32F);
				glBindImageTexture(1, screenTex, 0,
								GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA32F);
			}else{
				glBindImageTexture(0, screenTex, 0,
								GL_FALSE, 0, GL_READ_ONLY, GL_RGBA32F);
				glBindImageTexture(1, inputTex, 0,
								GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA32F);
			}

			glDispatchCompute(
				std::ceil(SCREEN_WIDTH / 32),
				std::ceil(SCREEN_HEIGHT / 30),
				1);
			glMemoryBarrier(GL_ALL_BARRIER_BITS);
			frame++;
		}

		updateHeldKeys();
		updateHeldMouse(window);
		auto np = std::chrono::high_resolution_clock::now();
		dtime= std::chrono::duration_cast<std::chrono::nanoseconds>
			(np-prev).count()/(1e9);
		prev = np;

		i++;
		if(i%60==0){
			float sec= std::chrono::duration_cast<std::chrono::milliseconds>(t1-pstep).count()/1e3;
			if(fps){
				std::cout << "fps: " << 60.0/sec <<std::endl;
			}
			pstep=t1;
		}

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		// int size[] = {0,0};
		// glfwGetWindowSize(window, size, size+1);

		shaders.useScreen();
		shaders.set1i("screen", 0,true);
		shaders.set3f("camera", camera ,true);
		// shaders.set2i("size", size,true);
		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(indices[0]),
					   GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}


	glfwDestroyWindow(window);
	glfwTerminate();
}


