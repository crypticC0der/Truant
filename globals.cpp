#include "globals.h"

bool shaderReadout=false;

std::string readFile(const char* path){
	std::string contents;
	std::ifstream inputstream;
	inputstream.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try{
		inputstream.open(path);
		std::stringstream fileStream;
		fileStream << inputstream.rdbuf();
		inputstream.close();
		contents = fileStream.str();
	}catch(std::ifstream::failure e){
		std::cout << "ERR"<<std::endl;
	}
	return contents;
}

std::string readFile(std::string path){
	std::string contents;
	std::ifstream inputstream;
	inputstream.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try{
		inputstream.open(path);
		std::stringstream fileStream;
		fileStream << inputstream.rdbuf();
		inputstream.close();
		contents = fileStream.str();
	}catch(std::ifstream::failure e){
		std::cout << "ERR"<<std::endl;
	}
	return contents;
}

std::string mix(std::string base,std::string addition){
	std::string output;
    size_t startPos = 0;
    size_t delimiterPos = base.find("{}");
    if (delimiterPos != std::string::npos) {
        output = base.substr(startPos, delimiterPos - startPos);
		return output + addition + base.substr(delimiterPos+2);
    }
	return "";
}
