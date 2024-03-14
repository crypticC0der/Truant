#include "shader.h"
#include "globals.h"
#include <stdexcept>

Shader ScreenFromPath(const char* vertexPath,const char* fragmentPath){
	std::string vertexCode=readFile(vertexPath);
	std::string fragmentCode=readFile(fragmentPath);
	return Shader(vertexCode,fragmentCode);
}

Shader::Shader(std::string vertexCode,std::string fragmentCode){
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

Shader ComputeFromPath(const char* computePath){
	return Shader(readFile(computePath));
}

Shader::Shader(std::string computeCode){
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

void Shader::set3f(const std::string &name,double* v) const{
	glUniform3f(glGetUniformLocation(ID,name.c_str()),v[0],v[1],v[2]);
}

void Shader::set3f(const std::string &name,float* v) const{
	glUniform3f(glGetUniformLocation(ID,name.c_str()),v[0],v[1],v[2]);
}

void Shader::set2i(const std::string &name,int* v) const{
	glUniform2i(glGetUniformLocation(ID,name.c_str()),v[0],v[1]);
}

void Shader::set1i(const std::string &name,int value) const{
	glUniform1i(glGetUniformLocation(ID,name.c_str()),value);
}

void Shader::set1f(const std::string &name,float value) const{
	glUniform1f(glGetUniformLocation(ID,name.c_str()),value);
}

void ShaderSet::setM4(const std::string &name,float* values,bool screen) const{
	if(screen){
		screenShader->setM4(name,values);
	}else{
		computeShader->setM4(name,values);
	}
}

void ShaderSet::set1i(const std::string &name,int value,bool screen) const{
	if(screen){
		screenShader->set1i(name,value);
	}else{
		computeShader->set1i(name,value);
	}
}

void ShaderSet::set2i(const std::string &name,int* v,bool screen) const{
	if(screen){
		screenShader->set2i(name,v);
	}else{
		computeShader->set2i(name,v);
	}
}

void ShaderSet::set1f(const std::string &name,float value,bool screen) const{
	if(screen){
		screenShader->set1f(name,value);
	}else{
		computeShader->set1f(name,value);
	}
}

void ShaderSet::set3f(const std::string &name,float* value,bool screen) const{
	if(screen){
		screenShader->set3f(name,value);
	}else{
		computeShader->set3f(name,value);
	}
}

void ShaderSet::set3f(const std::string &name,double* value,bool screen) const{
	if(screen){
		screenShader->set3f(name,value);
	}else{
		computeShader->set3f(name,value);
	}
}

void ShaderSet::set2f(const std::string &name,float* value,bool screen) const{
	if(screen){
		screenShader->set2f(name,value);
	}else{
		computeShader->set2f(name,value);
	}
}

void ShaderSet::set2f(const std::string &name,double* value,bool screen) const{
	if(screen){
		screenShader->set2f(name,value);
	}else{
		computeShader->set2f(name,value);
	}
}

void ShaderSet::useScreen(){screenShader->use();}
void ShaderSet::useCompute(){computeShader->use();}

ShaderSet::ShaderSet(const char* caPath){
	std::string caCode = readFile(caPath);
	caHash = caHasher(caCode);
	try{
		std::tuple<std::string,std::string> shaderCode = navigateTree(caCode);
		std::string fragCode = std::get<0>(shaderCode);
		std::string computeCode = std::get<1>(shaderCode);
		screenShader = new Shader(vertCode(),fragCode);
		computeShader = new Shader(computeCode);
	}catch(std::runtime_error e){
		std::cout << "failed to generate shaders" << std::endl;
		std::cout << "using null shaders" << std::endl;
		screenShader = new Shader(vertCode(),mix(fragCode(),""));
		computeShader = new Shader(mix(computeCode(true),""));
	}
}

bool ShaderSet::Update(const char* caPath){
	std::string caCode = readFile(caPath);
	size_t newHash = caHasher(caCode);
	if(newHash == caHash){
		return false;
	}else{
		caHash=newHash;
		try{
			std::tuple<std::string,std::string> shaderCode = navigateTree(caCode);
			std::string fragCode = std::get<0>(shaderCode);
			std::string computeCode = std::get<1>(shaderCode);
			delete screenShader;
			delete computeShader;
			if(shaderReadout){
				std::cout << std::endl << computeCode << std::endl << std::endl;
				std::cout << std::endl << fragCode << std::endl << std::endl;
			}
			screenShader = new Shader(vertCode(),fragCode);
			computeShader = new Shader(computeCode);
		}catch(std::runtime_error e){
			std::cout << "failed to generate shaders" << std::endl;
			if(!screenShader || !computeShader){
				screenShader = new Shader(vertCode(),mix(fragCode(),""));
				computeShader = new Shader(mix(computeCode(true),""));
				std::cout << "using null shaders" << std::endl;
			}else{
				std::cout << "not updating shaders" << std::endl;
			}
		}
		return true;
	}
}

void ShaderSet::HardUpdate(const char* caPath){
	std::string caCode = readFile(caPath);
	size_t newHash = caHasher(caCode);
	caHash=newHash;
	try{
		std::tuple<std::string,std::string> shaderCode = navigateTree(caCode);
		std::string fragCode = std::get<0>(shaderCode);
		std::string computeCode = std::get<1>(shaderCode);
		delete screenShader;
		delete computeShader;
		if(shaderReadout){
			std::cout << std::endl << computeCode << std::endl << std::endl;
			std::cout << std::endl << fragCode << std::endl << std::endl;
		}
		screenShader = new Shader(vertCode(),fragCode);
		computeShader = new Shader(computeCode);
	}catch(std::runtime_error e){
		std::cout << "failed to generate shaders" << std::endl;
		if(!screenShader || !computeShader){
			screenShader = new Shader(vertCode(),mix(fragCode(),""));
			computeShader = new Shader(mix(computeCode(true),""));
			std::cout << "using null shaders" << std::endl;
		}else{
			std::cout << "not updating shaders" << std::endl;
		}
	}
}


bool ShaderSet::Update(const char* cPath,const char* fragPath){
	std::string computeCode=readFile(cPath);
	std::string fragCode=readFile(fragPath);

	size_t newHash = caHasher(computeCode+fragCode);
	if(newHash == caHash){
		return false;
	}else{
		caHash=newHash;
		delete screenShader;
		delete computeShader;
		screenShader = new Shader(vertCode(),fragCode);
		computeShader = new Shader(computeCode);
		return true;
	}
}

ShaderSet::ShaderSet(const char* cPath,const char* fragPath){
	std::string computeCode=readFile(cPath);
	std::string fragCode=readFile(fragPath);

	caHash = caHasher(computeCode+fragCode);
	screenShader = new Shader(vertCode(),fragCode);
	computeShader = new Shader(computeCode);
}

std::string ShaderSet::vertCode(){
	return readFile("shaders/vertex.glsl");
}

std::string ShaderSet::computeCode(bool deterministic){
	if(deterministic){
		return readFile("shaders/compute_deterministic.glsl");
	}else{
		return readFile("shaders/compute.glsl");
	}
}

std::string ShaderSet::fragCode(){
	return readFile("shaders/fragment.glsl");
}
