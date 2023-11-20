#include<GL/glew.h>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>

class Shader{
	public:
		uint ID;
		Shader(const char* vPath,const char* fPath);
		Shader(const char* cPath);
		void use();
		void setM4(const std::string &name,float* values) const;
		void set1i(const std::string &name,int value) const;
		void set1f(const std::string &name,float value) const;
		void set2f(const std::string &name,float* value) const;
		void set2f(const std::string &name,double* value) const;
};

Shader::Shader(const char* vertexPath,const char* fragmentPath){
	std::string vertexCode;
	std::string fragmentCode;
	std::ifstream vShaderFile;
	std::ifstream fShaderFile;
	fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try{
		vShaderFile.open(vertexPath);
		fShaderFile.open(fragmentPath);
		std::stringstream vShaderStream,fShaderStream;

		vShaderStream << vShaderFile.rdbuf();
		fShaderStream << fShaderFile.rdbuf();

		vShaderFile.close();
		fShaderFile.close();

		vertexCode = vShaderStream.str();
		fragmentCode = fShaderStream.str();
	}catch(std::ifstream::failure e){
		std::cout << "ERR"<<std::endl;
	}
	const char* vShaderCode = vertexCode.c_str();
	const char* fShaderCode = fragmentCode.c_str();

	unsigned int vertex,fragment;
	int success;
	char infoLog[512];

	vertex = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertex,1,&vShaderCode,NULL);
	glCompileShader(vertex);
	glGetShaderiv(vertex,GL_COMPILE_STATUS,&success);
	if(!success){
		glGetShaderInfoLog(vertex,512,NULL,infoLog);
		std::cout << "vertex err " << infoLog << std::endl;
	}

	fragment = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragment,1,&fShaderCode,NULL);
	glCompileShader(fragment);
	glGetShaderiv(fragment,GL_COMPILE_STATUS,&success);
	if(!success){
		glGetShaderInfoLog(fragment,512,NULL,infoLog);
		std::cout << "fragment err " << infoLog << std::endl;
	}

	ID=glCreateProgram();
	glAttachShader(ID,vertex);
	glAttachShader(ID,fragment);
	glLinkProgram(ID);
	glGetProgramiv(ID,GL_LINK_STATUS,&success);
	if(!success){
		glGetShaderInfoLog(ID,512,NULL,infoLog);
		std::cout << "link err " << infoLog << std::endl;
	}

	glDeleteShader(vertex);
	glDeleteShader(fragment);
}

Shader::Shader(const char* computePath){
	std::string computeCode;
	std::ifstream cShaderFile;
	cShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try{
		cShaderFile.open(computePath);
		std::stringstream cShaderStream;

		cShaderStream << cShaderFile.rdbuf();

		cShaderFile.close();

		computeCode = cShaderStream.str();
	}catch(std::ifstream::failure e){
		std::cout << "ERR"<<std::endl;
	}
	const char* cShaderCode = computeCode.c_str();

	unsigned int compute;
	int success;
	char infoLog[512];

	compute= glCreateShader(GL_COMPUTE_SHADER);
	glShaderSource(compute,1,&cShaderCode,NULL);
	glCompileShader(compute);
	glGetShaderiv(compute,GL_COMPILE_STATUS,&success);
	if(!success){
		glGetShaderInfoLog(compute,512,NULL,infoLog);
		std::cout << "compute compilation err " << infoLog << std::endl;
	}

	ID=glCreateProgram();
	glAttachShader(ID,compute);
	glLinkProgram(ID);
	glGetProgramiv(ID,GL_LINK_STATUS,&success);
	if(!success){
		glGetShaderInfoLog(ID,512,NULL,infoLog);
		std::cout << "link err " << infoLog << std::endl;
	}

	glDeleteShader(compute);
}

void Shader::use(){
	glUseProgram(ID);
}

void Shader::setM4(const std::string &name,float * v) const{
	glUniformMatrix4fv(glGetUniformLocation(ID,name.c_str()),1,GL_FALSE,v);
}

void Shader::set2f(const std::string &name,double* v) const{
	glUniform2f(glGetUniformLocation(ID,name.c_str()),v[0],v[1]);
}

void Shader::set2f(const std::string &name,float* v) const{
	glUniform2f(glGetUniformLocation(ID,name.c_str()),v[0],v[1]);
}

void Shader::set1i(const std::string &name,int value) const{
	glUniform1i(glGetUniformLocation(ID,name.c_str()),value);
}

void Shader::set1f(const std::string &name,float value) const{
	glUniform1f(glGetUniformLocation(ID,name.c_str()),value);
}

class HotShader : public Shader{
	public:
		char** filePaths;
		std::hash<std::string> hasher;
		size_t hash;
		HotShader(char* vPath,char* fPath);
		HotShader(char* cPath);
		~HotShader(){
			free(filePaths);
		}
		bool tryRefresh();
};


HotShader::HotShader(char* vPath,char* fPath) :
	Shader(vPath,fPath){
	filePaths = new char*[2];
	filePaths[0] = vPath;
	filePaths[1] = fPath;
}


HotShader::HotShader(char* cPath) :
	Shader(cPath){
	filePaths = new char*[1];
	filePaths[0] = cPath;
	hash = hasher(cPath);
}

bool HotShader::tryRefresh(){
	std::string computeCode;
	std::ifstream cShaderFile;
	cShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try{
		cShaderFile.open(filePaths[0]);
		std::stringstream cShaderStream;

		cShaderStream << cShaderFile.rdbuf();

		cShaderFile.close();

		computeCode = cShaderStream.str();
		size_t nhash = hasher(computeCode);
		if(nhash==hash){
			return false;
		}
		hash=nhash;
	}catch(std::ifstream::failure e){
		std::cout << "ERR"<<std::endl;
	}
	const char* cShaderCode = computeCode.c_str();

	unsigned int compute;
	int success;
	char infoLog[512];

	compute= glCreateShader(GL_COMPUTE_SHADER);
	glShaderSource(compute,1,&cShaderCode,NULL);
	glCompileShader(compute);
	glGetShaderiv(compute,GL_COMPILE_STATUS,&success);
	if(!success){
		glGetShaderInfoLog(compute,512,NULL,infoLog);
		std::cout << "compute compilation err " << infoLog << std::endl;
	}

	ID=glCreateProgram();
	glAttachShader(ID,compute);
	glLinkProgram(ID);
	glGetProgramiv(ID,GL_LINK_STATUS,&success);
	if(!success){
		glGetShaderInfoLog(ID,512,NULL,infoLog);
		std::cout << "link err " << infoLog << std::endl;
	}
	glDeleteShader(compute);
	return true;
}
