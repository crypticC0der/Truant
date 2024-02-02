#include <bits/chrono.h>
#include <cstdio>
#include <fstream>
#include<iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <cstdlib>
#include "shader.h"
#include <png.h>
#include <pngconf.h>
#include <sstream>
#include "grammar/CAsyntaxLexer.h"
#include "grammar/CAsyntaxParser.h"

const unsigned int SCREEN_WIDTH = 1920;
const unsigned int SCREEN_HEIGHT = 1080;

const unsigned short OPENGL_MAJOR_VERSION = 4;
const unsigned short OPENGL_MINOR_VERSION = 6;

bool vSync = true;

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
	std::cout << "erroring" << std::endl;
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

antlr4::tree::ParseTree* getTree(std::string caDefinition){
	antlr4::ANTLRInputStream input(caDefinition);
	CAsyntaxLexer lexer(&input);
	antlr4::CommonTokenStream tokens(&lexer);

	tokens.fill();
	CAsyntaxParser parser(&tokens);
	auto tree = parser.prog();
	std::cout << tree->toStringTree(&parser) << std::endl << std::endl;
	return tree;
}

int main(int argc,char **argv)
{
	if(true){
		std::string caCode;
		std::ifstream caFile;
		caFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
		try{
			caFile.open("grammar/example.ca");
			std::stringstream caCodeStream;
			caCodeStream << caFile.rdbuf();
			caFile.close();
			caCode = caCodeStream.str();
		}catch(std::ifstream::failure e){
			std::cout << "ERR" <<std::endl;
		}
		auto tree = getTree(caCode);
		return 0;
	}

	char* filename;
	if(argc>=2){
		filename= argv[1];
	}else{
		filename=new char[]{"wowg.png"};
	}
	int v = pnginit(filename);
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


	GLFWwindow* window =
		glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "test", NULL, NULL);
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
	uint inputTex,screenTex;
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
	Shader screenShader = Shader("vertex.glsl","fragment.glsl");
	HotShader computeShader = HotShader("compute.glsl");
	errorHandle();


	int i=0;
	float t;


	float res[2] = {SCREEN_WIDTH,SCREEN_HEIGHT};
	double mpos[] = {0,0};
	auto t0 = std::chrono::high_resolution_clock::now();
	auto pstep = std::chrono::high_resolution_clock::now();
	while (!glfwWindowShouldClose(window))
	{
		glfwGetCursorPos(window, mpos, (mpos+1));
		if(mpos[0]>0 && mpos[0]<200){
			computeShader.tryRefresh();
		}

		auto t1 = std::chrono::high_resolution_clock::now();
		t= std::chrono::duration_cast<std::chrono::nanoseconds>
			(t1-t0).count()/(1e9);
		// std::cout << t << std::endl;
		// std::cout << mpos[0] << ", "<<mpos[1]<<std::endl;


		computeShader.use();
		computeShader.set1f("time",t);
		computeShader.set2f("mouse",mpos);
		computeShader.set2f("resolution",res);

		if ((i%2)==0){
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
		i++;
		if(i%60==0){
			float sec= std::chrono::duration_cast<std::chrono::milliseconds>(t1-pstep).count()/1e3;
			std::cout << "fps: " << 60.0/sec <<std::endl;
			pstep=t1;
		}

		glDispatchCompute(
			std::ceil(SCREEN_WIDTH / 30),
			std::ceil(SCREEN_HEIGHT / 30),
			1);
		glMemoryBarrier(GL_ALL_BARRIER_BITS);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		screenShader.use();
		screenShader.set1i("screen", 0);
		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(indices[0]),
					   GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}


	glfwDestroyWindow(window);
	glfwTerminate();
}


