#include <cstdio>
#include<iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <cstdlib>



const unsigned int SCREEN_WIDTH = 1920;
const unsigned int SCREEN_HEIGHT = 1180;

const unsigned short OPENGL_MAJOR_VERSION = 4;
const unsigned short OPENGL_MINOR_VERSION = 6;

bool vSync = false;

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


const char* screenVertexShaderSource = R"(#version 460 core
layout (location = 0) in vec3 pos;
layout (location = 1) in vec2 uvs;
out vec2 UVs;
void main()
{
	gl_Position = vec4(pos.x, pos.y, pos.z, 1.0);
	UVs = uvs;
})";

const char* screenFragmentShaderSource = R"(#version 460 core
out vec4 FragColor;
uniform sampler2D screen;
in vec2 UVs;
void main()
{
	FragColor = texture(screen, UVs);
})";

const char* screenComputeShaderSource = R"(#version 460 core
layout(local_size_x = 32, local_size_y = 32, local_size_z = 1) in;
layout(rgba32f, binding = 1) uniform image2D new;
layout(rgba32f, binding = 0) uniform image2D previous;
void main()
{
	ivec2 pixel_coords = ivec2(gl_GlobalInvocationID.xy);
	vec4 pixel = imageLoad(previous, pixel_coords);
    float s=0;
    float v=0;
    for(int i=-1;i<2;i++){
		for(int j=-1;j<2;j++){
			if(i!=0 || j !=0){
                v=imageLoad(previous,ivec2((pixel_coords.x+j)%1920,(pixel_coords.y+i)%1080)).x;
                if (v==1) s+=1;
			}
		}
    }
    if(s==3){
		imageStore(new, pixel_coords, vec4(1,1,1,1));
    } else if (s!=2) {
		imageStore(new, pixel_coords, vec4(0,0,0,0));
	} else {
		imageStore(new, pixel_coords, pixel.rrrr);
	}
})";

// const char* screenComputeShaderSource = R"(#version 460 core
// layout(local_size_x = 32, local_size_y = 32, local_size_z = 1) in;
// layout(rgba32f, binding = 0) uniform image2D previous;
// layout(rgba32f, binding = 1) uniform image2D new;
// void main()
// {
// 	ivec2 pixel_coords = ivec2(gl_GlobalInvocationID.xy);
// 	vec2 pixel = imageLoad(previous, pixel_coords).xy ;
//     pixel.rg += (vec2(gl_LocalInvocationID.xy) /vec2(gl_WorkGroupSize.xy)/600);
// 	float state= pixel.x;
// 	imageStore(new, pixel_coords, pixel.rggg);
// })";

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

int main()
{
	glfwInit();

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, OPENGL_MAJOR_VERSION);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, OPENGL_MINOR_VERSION);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

	GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "test", NULL, NULL);
	glfwMakeContextCurrent(window);
	glfwSwapInterval(vSync);


    // start GLEW extension handler
    glewExperimental = GL_TRUE;
    glewInit();
	glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);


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
	glVertexArrayAttribFormat(VAO, 1, 2, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat));

	glVertexArrayVertexBuffer(VAO, 0, VBO, 0, 5 * sizeof(GLfloat));
	glVertexArrayElementBuffer(VAO, EBO);


	//screen tex definition
	uint screenTex;
	glCreateTextures(GL_TEXTURE_2D, 1, &screenTex);
	glTextureStorage2D(screenTex, 1, GL_RGBA32F, SCREEN_WIDTH, SCREEN_HEIGHT);

	glTextureParameteri(screenTex, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(screenTex, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTextureParameteri(screenTex, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(screenTex, GL_TEXTURE_WRAP_T, GL_REPEAT);

	//input tex definition
	uint inputTex;
	glCreateTextures(GL_TEXTURE_2D, 1, &inputTex);
	float *tex_color_data = new GLfloat[4*SCREEN_WIDTH*SCREEN_HEIGHT];
	int s;
	for(int i=0;i<SCREEN_HEIGHT;i++){
	for(int j=0;j<SCREEN_WIDTH;j++){
		s= (rand()%2);
		for(int k=0;k<4;k++){
			tex_color_data[k+ 4*(j + i*SCREEN_WIDTH)]=s;
		}
	}
	}

	tex_color_data[4*(10+300*SCREEN_WIDTH)]=2;
	tex_color_data[4*(11+300*SCREEN_WIDTH)]=2;

	glBindTexture(GL_TEXTURE_2D,inputTex);
	glTextureStorage2D(inputTex, 1, GL_RGBA32F, SCREEN_WIDTH, SCREEN_HEIGHT);
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, GL_RGBA, GL_FLOAT, tex_color_data);

	glTextureParameteri(inputTex, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(inputTex, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTextureParameteri(inputTex, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(inputTex, GL_TEXTURE_WRAP_T, GL_REPEAT);

	// glTextureSubImage2D(inputTex,0,0,0,SCREEN_WIDTH,SCREEN_HEIGHT,GL_RGBA,GL_FLOAT,tex_color_data);

	//sgader compilation
	errorHandle();
	uint screenVertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(screenVertexShader, 1, &screenVertexShaderSource, NULL);
	glCompileShader(screenVertexShader);

	uint screenFragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(screenFragmentShader, 1, &screenFragmentShaderSource, NULL);
	glCompileShader(screenFragmentShader);

	//shader program linking
	uint screenShaderProgram = glCreateProgram();
	glAttachShader(screenShaderProgram, screenVertexShader);
	glAttachShader(screenShaderProgram, screenFragmentShader);
	glLinkProgram(screenShaderProgram);

	//clean up
	glDeleteShader(screenVertexShader);
	glDeleteShader(screenFragmentShader);


	//compute shader def
	uint computeShader = glCreateShader(GL_COMPUTE_SHADER);
	glShaderSource(computeShader, 1, &screenComputeShaderSource, NULL);
	glCompileShader(computeShader);


	int success;
    char infoLog[512];
    glGetShaderiv(computeShader,GL_COMPILE_STATUS,&success);
    if(!success){
		glGetShaderInfoLog(computeShader,512,NULL,infoLog);
		std::cout << "compute err " << infoLog << std::endl;
    }

	uint computeProgram = glCreateProgram();
	glAttachShader(computeProgram, computeShader);
	glLinkProgram(computeProgram);

	//clean up
	glDeleteShader(computeShader);

	int i=0;
	while (!glfwWindowShouldClose(window))
	{
		glUseProgram(computeProgram);

		if (i%2==0){
			glBindImageTexture(0, inputTex, 0, GL_FALSE, 0, GL_READ_ONLY, GL_RGBA32F);
			glBindImageTexture(1, screenTex, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA32F);
		}else{
			glBindImageTexture(0, screenTex, 0, GL_FALSE, 0, GL_READ_ONLY, GL_RGBA32F);
			glBindImageTexture(1, inputTex, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA32F);
		}
		i++;
		if(i%60==0){
			std::cout << "frame: " << i <<std::endl;
		}

		glDispatchCompute(std::ceil(SCREEN_WIDTH / 32), std::ceil(SCREEN_HEIGHT / 32), 1);
		glMemoryBarrier(GL_ALL_BARRIER_BITS);

		glUseProgram(screenShaderProgram);
		glUniform1i(glGetUniformLocation(screenShaderProgram, "screen"), 0);
		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(indices[0]), GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}


	glfwDestroyWindow(window);
	glfwTerminate();
}
