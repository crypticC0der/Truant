#version 460 core
out vec4 FragColor;
uniform sampler2D screen;
uniform vec3 camera;
in vec2 UVs;
void main() {
	float r = texture(screen, UVs).x;
	switch(int(r)){
		case 0: FragColor = vec4(0,0,0,1); break;
		case 1: FragColor = vec4(0,1,0,1); break;
		case 2: FragColor = vec4(1,0,0,1); break;
		default: FragColor = vec4(0,0,0,1); break;
	}
}
