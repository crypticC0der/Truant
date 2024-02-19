#ifndef GLOBALS_H_
#define GLOBALS_H_

#include <string>
#include <iostream>
#include <fstream>
#include <sstream>

const int SCREEN_WIDTH = 1920;
const int SCREEN_HEIGHT = 1080;

const unsigned short OPENGL_MAJOR_VERSION = 4;
const unsigned short OPENGL_MINOR_VERSION = 6;

extern bool shaderReadout;

std::string readFile(const char* path);
std::string readFile(std::string path);
std::string mix(std::string base,std::string addition);

#endif // GLOBALS_H_
