#include "shader.h"

Shader ScreenFromPath(const char* vertexPath,const char* fragmentPath){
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
	return Shader(computeCode);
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
	std::string caCode;
	std::ifstream caFile;
	caFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try{
		caFile.open(caPath);
		std::stringstream caStream;

		caStream << caFile.rdbuf();

		caFile.close();

		caCode = caStream.str();
	}catch(std::ifstream::failure e){
		std::cout << "ERR"<<std::endl;
	}

	caHash = caHasher(caCode);
	std::tuple<std::string,std::string> shaderCode = navigateTree(caCode);
	std::string fragCode = std::get<0>(shaderCode);
	std::string computeCode = std::get<1>(shaderCode);
	screenShader = new Shader(vertCode,fragCode);
	computeShader = new Shader(computeCode);
}

bool ShaderSet::Update(const char* caPath){
	std::string caCode;
	std::ifstream caFile;
	caFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try{
		caFile.open(caPath);
		std::stringstream caStream;

		caStream << caFile.rdbuf();

		caFile.close();

		caCode = caStream.str();
	}catch(std::ifstream::failure e){
		std::cout << "ERR"<<std::endl;
	}

	size_t newHash = caHasher(caCode);
	if(newHash == caHash){
		return false;
	}else{
		caHash=newHash;
		std::tuple<std::string,std::string> shaderCode = navigateTree(caCode);
		std::string fragCode = std::get<0>(shaderCode);
		std::string computeCode = std::get<1>(shaderCode);
		delete screenShader;
		delete computeShader;
		screenShader = new Shader(vertCode,fragCode);
		computeShader = new Shader(computeCode);
		return true;
	}
}

bool ShaderSet::Update(const char* cPath,const char* fragPath){

	std::string computeCode;
	std::ifstream cShaderFile;
	cShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try{
		cShaderFile.open(cPath);
		std::stringstream cShaderStream;

		cShaderStream << cShaderFile.rdbuf();

		cShaderFile.close();

		computeCode = cShaderStream.str();
	}catch(std::ifstream::failure e){
		std::cout << "comp ERR"<<std::endl;
	}

	std::string fragCode;
	std::ifstream fShaderFile;
	cShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try{
		fShaderFile.open(fragPath);
		std::stringstream fShaderStream;

		fShaderStream << fShaderFile.rdbuf();

		fShaderFile.close();

		fragCode = fShaderStream.str();
	}catch(std::ifstream::failure e){
		std::cout << "frag ERR"<<std::endl;
	}


	size_t newHash = caHasher(computeCode+fragCode);
	if(newHash == caHash){
		return false;
	}else{
		caHash=newHash;
		delete screenShader;
		delete computeShader;
		screenShader = new Shader(vertCode,fragCode);
		computeShader = new Shader(computeCode);
		return true;
	}
}

ShaderSet::ShaderSet(const char* cPath,const char* fragPath){

	std::string computeCode;
	std::ifstream cShaderFile;
	cShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try{
		cShaderFile.open(cPath);
		std::stringstream cShaderStream;

		cShaderStream << cShaderFile.rdbuf();

		cShaderFile.close();

		computeCode = cShaderStream.str();
	}catch(std::ifstream::failure e){
		std::cout << "comp ERR"<<std::endl;
	}

	std::string fragCode;
	std::ifstream fShaderFile;
	cShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try{
		fShaderFile.open(fragPath);
		std::stringstream fShaderStream;

		fShaderStream << fShaderFile.rdbuf();

		fShaderFile.close();

		fragCode = fShaderStream.str();
	}catch(std::ifstream::failure e){
		std::cout << "frag ERR"<<std::endl;
	}

	caHash = caHasher(computeCode+fragCode);
	screenShader = new Shader(vertCode,fragCode);
	computeShader = new Shader(computeCode);
}
