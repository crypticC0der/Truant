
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
const float GR=1.618033988749;

int calls=0;
float rand(vec2 co){
	calls+=1;
    return fract(sin(dot(co.xy/vec2(1920,1080) +0.01,
						 vec2(mod(GR*time,5)+7.274,
							  78.233+calls) ))
				 * (mod(GR*calls,10000)+43758.5453123));
}

int ReadFromImage(ivec2 diff){
	ivec2 within_group = ivec2(gl_LocalInvocationID.xy) + diff;
	return sharedData[within_group.x][within_group.y];
}

int ReadFromImageHard(ivec2 coords){
	return int(imageLoad(previous, ivec2(mod(coords,ivec2(SCREEN_WIDTH,SCREEN_HEIGHT)))).r);
}

float moore(int state,ivec2 coords){
    float s=0;
    int v=0;
    for(int i=-1;i<2;i++){
		for(int j=-1;j<2;j++){
			if(i!=0 || j !=0){
                v=ReadFromImage(ivec2(i,j));
                if (v==state) s+=1;
			}
		}
    }
	return s;
}

float neumann(int state,ivec2 coords){
    float s=0;
    int v=0;
    for(int i=-1;i<2;i+=2){
		v=ReadFromImage(ivec2(i,0));
		if (v==state) s+=1;
		v=ReadFromImage(ivec2(0,i));
		if (v==state) s+=1;
    }
	return s;
}

void main()
{
	ivec2 pixel_coords = ivec2((gl_WorkGroupID.xy*30) +
								gl_LocalInvocationID.xy)-1;
	int r = int(imageLoad(previous, ivec2(mod(pixel_coords,ivec2(SCREEN_WIDTH,SCREEN_HEIGHT)))).r);
	sharedData[gl_LocalInvocationID.x][gl_LocalInvocationID.y]=r;
	float randy = rand(pixel_coords);

	memoryBarrierShared();
	barrier();

	if((gl_LocalInvocationID.x == 0 || gl_LocalInvocationID.x == 31 ||
		gl_LocalInvocationID.y == 0 || gl_LocalInvocationID.y == 31)){
		return;
	}
	float v=r;

	{}
	imageStore(new, pixel_coords, vec4(v));
}
