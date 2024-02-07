#include<GL/glew.h>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <tuple>
#include <unordered_map>
#include "CAParse.h"

class Shader{
	public:
		uint ID;
		Shader(std::string vertCode,std::string fragCode);
		Shader(std::string computeCode);
		void use();
		void setM4(const std::string &name,float* values) const;
		void set1i(const std::string &name,int value) const;
		void set2i(const std::string &name,int* value) const;
		void set1f(const std::string &name,float value) const;
		void set2f(const std::string &name,float* value) const;
		void set2f(const std::string &name,double* value) const;
		void set3f(const std::string &name,float* value) const;
		void set3f(const std::string &name,double* value) const;
};

class ShaderSet{
	private:
		std::hash<std::string> caHasher;
		size_t caHash;
		Shader *screenShader;
		Shader *computeShader;
		const std::string vertCode =
			"#version 460 core\n"
			"layout (location = 0) in vec3 pos;\n"
			"layout (location = 1) in vec2 uvs;\n"
			"out vec2 UVs;\n"
			"\n"
			"void main()\n"
			"{\n"
			"	gl_Position = vec4(pos.x, pos.y, pos.z, 1.0);\n"
			"	UVs = uvs;\n"
			"}";
	public:
		ShaderSet(const char* caPath);
		ShaderSet(const char* cPath,const char* fPath);
		bool Update(const char* caPath);
		bool Update(const char* cPath,const char* fPath);
		void useScreen();
		void useCompute();
		void setM4(const std::string &name,float* values,bool screenShader) const;
		void set1i(const std::string &name,int value,bool screenShader) const;
		void set2i(const std::string &name,int* value,bool screenShader) const;
		void set1f(const std::string &name,float value,bool screenShader) const;
		void set2f(const std::string &name,float* value,bool screenShader) const;
		void set2f(const std::string &name,double* value,bool screenShader) const;
		void set3f(const std::string &name,double* value,bool screenShader) const;
		void set3f(const std::string &name,float* value,bool screenShader) const;
};

Shader ScreenFromPath(const char* vertexPath,const char* fragmentPath);
Shader ComputeFromPath(const char* computePath);
