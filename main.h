#ifndef MAIN_H_
#define MAIN_H_
#include <algorithm>
#include <bits/chrono.h>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include "shader.h"
#include "CAParse.h"
#include "pnghandle.h"
#include "globals.h"
#include <list>
#include <sstream>
#include <cstring>

bool vSync = true;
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

uint inputTex,screenTex;
uint* ctex;
uint8_t *tex_data;

char* imageFile;
char* caFile;


int frame;
float dtime;
bool paused=false;
bool showChange=false;
bool singleStep=false;
bool fps=false;
float camera[3]{0.0f,0.0f,4};
float spdMul=0.2f;

int px{-1},py{-1};
std::list<int> keysHeld;
std::list<int> mousePress;

std::string currentInput;
bool inputtingText=false;

void errorHandle();

void HandleKeyDown(GLFWwindow* window, int key, int scancode,int action,int mods);
void HandleTextInput(std::string str);
void UpdateShader(bool hard);
void ForceComputeAll();
void updateHeldKeys();
void key_callback(GLFWwindow* window, int key, int scancode,int action,int mods);
void char_callback(GLFWwindow* window,unsigned int character);
void decrementData(uint8_t* data);
void incrementData(uint8_t* data);

void mouse_button_callback(GLFWwindow* window, int button, int action,int mods);
void updateHeldMouse(GLFWwindow* window);
int main(int argc,char **argv);

#endif
