#include "main.h"
#include "globals.h"
#include <cstdint>
#include <unistd.h>

void errorHandle(){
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
			case GL_INVALID_OPERATION:
				std::cerr << "OpenGL Error: GL_INVALID_OPERATION" << std::endl;
				break;
			// Add more cases as needed
			default:
				std::cerr << "OpenGL Error: " << error << std::endl;
				break;
		}
	}

}

void decrementData(uint8_t* data){
	auto it = CAListener::used_nums.find((int)(*data));
	if(it!=CAListener::used_nums.end()){
		if(it!=CAListener::used_nums.begin()){
			*data = (uint8_t)(*std::prev(it));
		}else{
			*data = (uint8_t)(*std::prev(CAListener::used_nums.end()));
		}
	}else{
		*data = (uint8_t)(*CAListener::used_nums.end());
	}
}

void incrementData(uint8_t* data){
	auto it = CAListener::used_nums.find((int)(*data));
	if(it!=CAListener::used_nums.end()){
		it = std::next(it);
		if(it!=CAListener::used_nums.end()){
			*data = (uint8_t)(*it);
		}else{
			*data = (uint8_t)(*CAListener::used_nums.begin());
		}
	}else{
		*data = (uint8_t)(*CAListener::used_nums.begin());
	}
}

void updateHeldKeys(){
	if(inputtingText){
		return;
	}
	float spd = spdMul*dtime/sqrt(camera[2]);
	for(auto key : keysHeld){
		switch(key){
			//up down
			case GLFW_KEY_W:
			case GLFW_KEY_UP:
				camera[1]+=spd*1.7f;
				break;
			case GLFW_KEY_S:
			case GLFW_KEY_DOWN:
				camera[1]-=spd*1.7f;
				break;
			//left right
			case GLFW_KEY_A:
			case GLFW_KEY_LEFT:
				camera[0]-=spd;
				break;
			case GLFW_KEY_D:
			case GLFW_KEY_RIGHT:
				camera[0]+=spd;
				break;
			//zoom
			case GLFW_KEY_MINUS:
			case GLFW_KEY_Q:
				camera[2]-=camera[2]*dtime;
				break;
			case GLFW_KEY_EQUAL:
			case GLFW_KEY_E:
				camera[2]+=camera[2]*dtime;
				break;
			case GLFW_KEY_O:
				spdMul-=spdMul*dtime;
				break;
			case GLFW_KEY_P:
				spdMul+=spdMul*dtime;
				break;
		}
	}
	camera[2] = std::max(camera[2],1.0f);
}

void updateHeldMouse(GLFWwindow* window){
	for(auto key : mousePress){
		mouse_button_callback(window,key,GLFW_REPEAT,0);
	}
}

#define mod(a,b) (a%b+b)%b

void mouse_button_callback(GLFWwindow* window, int button, int action,int mods){
	if(action==GLFW_PRESS){
		mousePress.push_back(button);
	}else if(action==GLFW_RELEASE){
		mousePress.remove(button);
	}

	if(button==GLFW_MOUSE_BUTTON_LEFT || button==GLFW_MOUSE_BUTTON_RIGHT){
		double mpos[] = {0,0};
		glfwGetCursorPos(window, mpos, (mpos+1));
		int x{(int)mpos[0]},y{(int)mpos[1]};
		int width, height;
		glfwGetWindowSize(window, &width, &height);

		y= height-y;

		x= ((x-SCREEN_WIDTH/2)/camera[2] + (SCREEN_WIDTH/2) + camera[0]*SCREEN_WIDTH);
		y= ((y-SCREEN_HEIGHT/2)/camera[2] + (SCREEN_HEIGHT/2) + camera[1]*SCREEN_HEIGHT);
		x = mod(x, SCREEN_WIDTH);
		y = mod(y, SCREEN_HEIGHT);
		std::cout << "x: " << x << "\t\ty:" << y <<std::endl;

		if(px!=x || py!=y){
			px=x;py=y;
			if((frame%2)==1){
				glBindTexture(GL_TEXTURE_2D,screenTex);
			}else{
				glBindTexture(GL_TEXTURE_2D,inputTex);
			}
			if(action==GLFW_PRESS || !paused){
				tex_data = new uint8_t[SCREEN_WIDTH*SCREEN_HEIGHT];
				glGetTexImage(GL_TEXTURE_2D , 0, texFormat, texType, tex_data);
			}
			switch (button) {
				case GLFW_MOUSE_BUTTON_LEFT:
					incrementData(tex_data + (SCREEN_WIDTH*y + x));
					break;
				case GLFW_MOUSE_BUTTON_RIGHT:
					decrementData(tex_data + (SCREEN_WIDTH*y + x));
					break;
				default:
					*(tex_data + (SCREEN_WIDTH*y + x))=0;
					break;
			}
			glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT,
							texFormat, texType, tex_data);
		}
		if((mousePress.empty() || !paused) && tex_data){
			ForceComputeAll();
			free(tex_data);
			tex_data=nullptr;
		}
		if(mousePress.empty()){
			px=-1;py=-1;
		}
	}
}

void UpdateShader(bool hard){
	bool changed=true;
	if(hard){
		shaders->HardUpdate(caFile);
		std::cout << "reloaded file" << std::endl;
	}else{
		if(shaders->Update(caFile)){
			std::cout << "reloaded file" << std::endl;
		}else{
			std::cout << "file unchanged, reload unneeded" << std::endl;
			changed=false;
		}
	}
	if(changed){
		ForceComputeAll();
	}

}

void ForceComputeAll(){
	uint8_t* rtex_data = new uint8_t[SCREEN_WIDTH*SCREEN_HEIGHT];
	for(int i=0;i<SCREEN_WIDTH*SCREEN_HEIGHT;i++){
		rtex_data[i]=1;
	}
	if ((frame%2)==0){
		glBindTexture(GL_TEXTURE_2D, ctex[0]);
	}else{
		glBindTexture(GL_TEXTURE_2D, ctex[1]);
	}
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT,
					texFormat, texType, rtex_data);
	free(rtex_data);
	std::cout << "all cells will be computed this frame (i think)" <<std::endl;

}

void HandleKeyDown(GLFWwindow* window, int key, int scancode,int action,int mods){

	switch (key){
		case GLFW_KEY_F:
			fps=!fps;
			break;
		case GLFW_KEY_SPACE:
		case GLFW_KEY_ESCAPE:
			paused=!paused;
			break;
		case GLFW_KEY_V:
			vSync=!vSync;
			glfwSwapInterval(vSync);
			break;
		case GLFW_KEY_R:{
			uint8_t* rtex_data = new uint8_t[SCREEN_WIDTH*SCREEN_HEIGHT];
			for(int i=0;i<SCREEN_WIDTH*SCREEN_HEIGHT;i++){
				rtex_data[i]=0;
			}
			if ((frame%2)==0){
				glBindTexture(GL_TEXTURE_2D, inputTex);
			}else{
				glBindTexture(GL_TEXTURE_2D, screenTex);
			}
			glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT,
							texFormat, texType, rtex_data);
			free(rtex_data);
			std::cout << "values cleared (i think)" <<std::endl;
			ForceComputeAll();
			break;
		}
		case GLFW_KEY_U:
			UpdateShader(mods==GLFW_MOD_SHIFT);
			break;
		case GLFW_KEY_ENTER:
			if(inputtingText){
				HandleTextInput(currentInput);
				currentInput="";
			}
			inputtingText=!inputtingText;
			break;
		case GLFW_KEY_BACKSPACE:
			if(!currentInput.empty()){
				currentInput.erase(currentInput.length()-1);
			}
			std::cout << "inputting Text: " <<currentInput << std::endl;
			break;
		case GLFW_KEY_PERIOD:
			singleStep=true;
			break;
		case GLFW_KEY_C:
			shaderReadout=!shaderReadout;
			break;
		case GLFW_KEY_Y:
			showChange=!showChange;
			break;
	}
}

void HandleTextInput(std::string input){
	if(input.length()>4){
		std::string mode = input.substr(0,3);
		std::string text = input.substr(4);
		if(mode=="caf"){
			std::cout << "reading automaton from " << text << " attempt" <<std::endl;
			strcpy(caFile,text.c_str());
			UpdateShader(true);
		}else{
			std::cout << "query word " << mode << " not understood" <<std::endl;
		}
	}
}

void char_callback(GLFWwindow* window,unsigned int character){
	if(inputtingText){
		currentInput+=(char)(character);
		std::cout << "inputting Text: " <<currentInput << std::endl;
	}
}

void key_callback(GLFWwindow* window, int key, int scancode,int action,int mods){
	if(action==GLFW_PRESS){
		if(!inputtingText || key==GLFW_KEY_ENTER || key==GLFW_KEY_BACKSPACE){
			HandleKeyDown(window, key, scancode, action, mods);
		}
		keysHeld.push_back(key);
	}else if(action==GLFW_RELEASE){
		keysHeld.remove(key);
	}
}

int main(int argc,char **argv) {
	if(argc>=2){
		caFile = argv[1];
	}else{
		caFile = new char[]{"grammar/fire.ca"};
	}
	int* ch = new int[1];
	unsigned long* rb;
	unsigned char* img_data;
	if(argc>=3){
		imageFile= argv[2];
		pnginit(imageFile);
		rb = new unsigned long[1];
		img_data =read_image(ch, rb);
		readpng_cleanup();
	}else{
		img_data = new unsigned char[SCREEN_WIDTH*SCREEN_HEIGHT];
		srand(time(NULL));
		for(int i=0;i<SCREEN_HEIGHT*SCREEN_WIDTH;i++){
			img_data[i]=(rand()%2);
		}
		*ch=1;
	}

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
	glfwWindowHintString(GLFW_X11_CLASS_NAME,"automaton");


	GLFWwindow* window =
		glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, caFile, NULL, NULL);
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

	errorHandle();

	uint* tex=new uint[4];
	glCreateTextures(GL_TEXTURE_2D, 4, tex);
	inputTex=tex[0];
	screenTex=tex[1];
	ctex = new uint[2]{tex[2],tex[3]};

	for(int i=0;i<4;i++){
		glTextureParameteri(tex[i], GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTextureParameteri(tex[i], GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTextureParameteri(tex[i], GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTextureParameteri(tex[i], GL_TEXTURE_WRAP_T, GL_REPEAT);
	}


	for(int i=0;i<2;i++){
		glBindTexture(GL_TEXTURE_2D,tex[2*i +1]);
		glTextureStorage2D(tex[2*i +1], 1, texFormatType, SCREEN_WIDTH, SCREEN_HEIGHT);
	}

	free(tex);

	// glTextureParameteri(screenTex, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    // glTextureParameteri(screenTex, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    // glTextureParameteri(screenTex, GL_TEXTURE_WRAP_S, GL_REPEAT);
    // glTextureParameteri(screenTex, GL_TEXTURE_WRAP_T, GL_REPEAT);

	//input tex definition
	uint8_t *tex_color_data = new uint8_t[SCREEN_WIDTH*SCREEN_HEIGHT];
	uint8_t *tex_change_data = new uint8_t[SCREEN_WIDTH*SCREEN_HEIGHT];

	//TODO: read from image
	int k=0;
	#define imgidx k + (*ch)*(j+(SCREEN_HEIGHT-(i+1))*SCREEN_WIDTH)
	#define texidx k + (j+i*SCREEN_WIDTH)
	for(int i=0;i<SCREEN_HEIGHT;i++){
	for(int j=0;j<SCREEN_WIDTH;j++){
		tex_color_data[texidx]=*(img_data+imgidx);
		tex_change_data[texidx]=1;
	}
	}


	glBindTexture(GL_TEXTURE_2D,inputTex);
	glTexImage2D(GL_TEXTURE_2D, 0, texFormatType, SCREEN_WIDTH, SCREEN_HEIGHT, 0, texFormat, texType, tex_color_data);

	errorHandle();
	glBindTexture(GL_TEXTURE_2D,ctex[0]);
	glTexImage2D(GL_TEXTURE_2D, 0, texFormatType, SCREEN_WIDTH, SCREEN_HEIGHT, 0, texFormat, texType, tex_change_data);

	free(tex_color_data);
	free(tex_change_data);

	//sgader compilation
	// ShaderSet shaders = ShaderSet("shaders/compute.glsl","shaders/firef.glsl");
	shaders = new ShaderSet(caFile);
	errorHandle();


	frame=0;
	float t;

	glfwSetKeyCallback(window, key_callback);
	glfwSetMouseButtonCallback(window,mouse_button_callback);
	glfwSetCharCallback(window, char_callback);

	float res[2] = {SCREEN_WIDTH,SCREEN_HEIGHT};
	double mpos[] = {0,0};
	auto t0 = std::chrono::high_resolution_clock::now();
	auto prev = std::chrono::high_resolution_clock::now();
	auto pstep = std::chrono::high_resolution_clock::now();
	int i=0;
	while (!glfwWindowShouldClose(window))
	{
		glfwGetCursorPos(window, mpos, (mpos+1));

		auto t1 = std::chrono::high_resolution_clock::now();
		t= std::chrono::duration_cast<std::chrono::nanoseconds>
			(t1-t0).count()/(1e9);
		// std::cout << t << std::endl;
		// std::cout << mpos[0] << ", "<<mpos[1]<<std::endl;


		shaders->useCompute();
		shaders->set1f("time",t,false);
		shaders->set2f("mouse",mpos,false);
		shaders->set2f("resolution",res,false);


		if(!paused || singleStep){
			if((frame%2)==1){
				glBindImageTexture(1, inputTex, 0,
								GL_FALSE, 0, GL_WRITE_ONLY, texFormatType);
				glBindImageTexture(0, screenTex, 0,
								GL_FALSE, 0, GL_READ_ONLY, texFormatType);
				glBindImageTexture(3, ctex[0], 0,
								GL_FALSE, 0, GL_WRITE_ONLY, texFormatType);
				glBindImageTexture(2, ctex[1], 0,
								GL_FALSE, 0, GL_READ_WRITE, texFormatType);
			}else{
				glBindImageTexture(0, inputTex, 0,
								GL_FALSE, 0, GL_READ_ONLY, texFormatType);
				glBindImageTexture(1, screenTex, 0,
								GL_FALSE, 0, GL_WRITE_ONLY, texFormatType);
				glBindImageTexture(2, ctex[0], 0,
								GL_FALSE, 0, GL_READ_WRITE, texFormatType);
				glBindImageTexture(3, ctex[1], 0,
								GL_FALSE, 0, GL_WRITE_ONLY, texFormatType);

			}

			frame++;
			glDispatchCompute(
				std::ceil(SCREEN_WIDTH / 30),
				std::ceil(SCREEN_HEIGHT / 30),
				1);
			glMemoryBarrier(GL_ALL_BARRIER_BITS);
		}

		singleStep=false;

		glfwPollEvents();
		updateHeldKeys();
		updateHeldMouse(window);
		auto np = std::chrono::high_resolution_clock::now();
		dtime= std::chrono::duration_cast<std::chrono::nanoseconds>
			(np-prev).count()/(1e9);
		prev = np;

		i++;
		if(i%1000==0){
			float sec= std::chrono::duration_cast<std::chrono::milliseconds>(t1-pstep).count()/1e3;
			if(fps){
				std::cout << "fps: " << 1000.0/sec << "," << i << std::endl;
			}
			pstep=t1;
		}

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		// int size[] = {0,0};
		// glfwGetWindowSize(window, size, size+1);

		shaders->useScreen();
		if(showChange){
			if((frame%2)==1){
				glBindTexture(GL_TEXTURE_2D,ctex[1]);
			}else{
				glBindTexture(GL_TEXTURE_2D,ctex[0]);
			}
		}else{
			if((frame%2)==1){
				glBindTexture(GL_TEXTURE_2D,screenTex);
			}else{
				glBindTexture(GL_TEXTURE_2D,inputTex);
			}
		}
		shaders->set1i("screen", 0 ,true);
		shaders->set3f("camera", camera ,true);
		// shaders.set2i("size", size,true);
		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(indices[0]),
					   GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(window);
	}


	glfwDestroyWindow(window);
	glfwTerminate();
	free(shaders);
}
