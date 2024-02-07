#version 460 core
layout(local_size_x = 32, local_size_y = 32, local_size_z = 1) in;
layout(rgba32f, binding = 1) uniform image2D new;
layout(rgba32f, binding = 0) uniform image2D previous;
uniform float time;
uniform vec2 mouse;
uniform vec2 resolution;
const int SCREEN_WIDTH = 1920;
const int SCREEN_HEIGHT = 1080;
shared int sharedData[32][32];

int ReadFromImage(ivec2 diff){
	ivec2 within_group = ivec2(gl_LocalInvocationID.xy) + diff;
	return sharedData[within_group.x][within_group.y];
}

int ReadFromImageHard(ivec2 coords){
	return int(imageLoad(previous, ivec2(mod(coords,ivec2(SCREEN_WIDTH,SCREEN_HEIGHT)))).r);
}

void main()
{
	ivec2 pixel_coords = ivec2((gl_WorkGroupID.xy*30) +
							   gl_LocalInvocationID.xy)-1;
	int r = int(imageLoad(previous, ivec2(mod(pixel_coords,ivec2(SCREEN_WIDTH,SCREEN_HEIGHT)))).r);
	sharedData[gl_LocalInvocationID.x][gl_LocalInvocationID.y]=r;

	memoryBarrierShared();
	barrier();

	if((gl_LocalInvocationID.x == 0 || gl_LocalInvocationID.x == 31 ||
	   gl_LocalInvocationID.y == 0 || gl_LocalInvocationID.y == 31)){
		return;
	}

	//at this point x,y = {1..30}

	imageStore(new, pixel_coords,
			   vec4(v));
}
