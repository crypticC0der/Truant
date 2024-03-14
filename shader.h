#ifndef SHADER_H_
#define SHADER_H_

#include <GL/glew.h>
#include <cstddef>
#include <string>
#include <tuple>
#include <unordered_map>
#include "CAParse.h"
#include "globals.h"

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
		static std::string vertCode();
	public:
		static std::string computeCode(bool deterministic);
		static std::string fragCode();
		ShaderSet(const char* caPath);
		ShaderSet(const char* cPath,const char* fPath);
		bool Update(const char* caPath);
		void HardUpdate(const char* caPath);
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

#endif
