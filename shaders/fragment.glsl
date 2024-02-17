#version 460 core
out vec4 FragColor;
uniform sampler2D screen;
uniform vec3 camera;
uniform ivec2 size;
in vec2 UVs;
void main() {
	float r = texture(screen, ((UVs-0.5f)/camera.z + 0.5f) + camera.xy).x;
	switch(int(r)){
		{}
		default: FragColor = vec4(0,0,0,1);break;
	}
}
