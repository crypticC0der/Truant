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
ShaderSet* shaders;


const float vertices[] =
{
	-1.0f, -1.0f , 0.0f, 0.0f, 0.0f,
	-1.0f,  1.0f , 0.0f, 0.0f, 1.0f,
	 1.0f,  1.0f , 0.0f, 1.0f, 1.0f,
	 1.0f, -1.0f , 0.0f, 1.0f, 0.0f,
};

const uint indices[] =
{
	0, 2, 1,
	0, 3, 2
};

png_struct* png_ptr;
png_info* info_ptr;
int bit_depth, color_type;

uint inputTex,screenTex;
float *tex_data;

char* imageFile;
char* caFile;

int frame;
float dtime;
bool paused=false;
bool fps=false;
float camera[3]{0.0f,0.0f,4};
float spdMul=0.2f;

int px{-1},py{-1};
std::list<int> keysHeld;
std::list<int> mousePress;


void errorHandle();

int pnginit(char* file);
unsigned char* read_image(int *Channels,unsigned long *RowBytes);
void readpng_cleanup();

void updateHeldKeys();
void key_callback(GLFWwindow* window, int key, int scancode,int action,int mods);
void decrementData(float* data);
void incrementData(float* data);

void mouse_button_callback(GLFWwindow* window, int button, int action,int mods);
void updateHeldMouse(GLFWwindow* window);
int main(int argc,char **argv);
