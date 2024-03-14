
#version 460 core
layout(local_size_x = 32, local_size_y = 32, local_size_z = 1) in;
layout(r8ui, binding = 1) uniform uimage2D new;
layout(r8ui, binding = 0) uniform uimage2D previous;
layout(r8ui, binding = 2) uniform uimage2D readChange;
layout(r8ui, binding = 3) uniform uimage2D writeChange;
uniform float time;
uniform vec2 mouse;
uniform vec2 resolution;
const int SCREEN_WIDTH = 1920;
const int SCREEN_HEIGHT = 1080;
shared uint sharedData[32][32];
const float GR=1.618033988749;

int calls=0;
float rand(vec2 co){
	calls+=1;
    return fract(sin(dot(co.xy/vec2(1920,1080) +0.01,
						 vec2(mod(GR*time,5)+7.274,
							  78.233+calls) ))
				 * (mod(GR*calls,10000)+43758.5453123));
}

uint ReadFromImage(ivec2 diff){
	ivec2 within_group = ivec2(gl_LocalInvocationID.xy) + diff;
	return sharedData[within_group.x][within_group.y];
}

uint ReadFromImageHard(ivec2 coords){
	return imageLoad(previous, ivec2(mod(coords,ivec2(SCREEN_WIDTH,SCREEN_HEIGHT)))).r;
}

int moore(uint state,ivec2 coords){
    int s=0;
    uint v=0;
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

int neumann(uint state,ivec2 coords){
    int s=0;
    uint v=0;
    for(int i=-1;i<2;i+=2){
		v=ReadFromImage(ivec2(i,0));
		if (v==state) s+=1;
		v=ReadFromImage(ivec2(0,i));
		if (v==state) s+=1;
    }
	return s;
}

void ignore(){
	uint r=0;
	uint v=0;
	ivec2 pixel_coords=ivec2(0,0);
	float randy=0;
}

void main()
{
	ivec2 pixel_coords = ivec2((gl_WorkGroupID.xy*30) +
								gl_LocalInvocationID.xy)-1;
	ivec2 texSpace=ivec2(mod(pixel_coords,ivec2(SCREEN_WIDTH,SCREEN_HEIGHT)));
	uint r = imageLoad(previous, texSpace).r;
	sharedData[gl_LocalInvocationID.x][gl_LocalInvocationID.y]=r;


	uint oldChange=imageLoad(readChange,texSpace).r;
	if((gl_LocalInvocationID.x == 0 || gl_LocalInvocationID.x == 31 ||
		gl_LocalInvocationID.y == 0 || gl_LocalInvocationID.y == 31)){
		return;
	}

	imageStore(readChange,texSpace,uvec4(0));

	if(oldChange==0){
		return;
	}

	memoryBarrierShared();
	barrier();

	uint v=r;
	{}

	imageStore(new, pixel_coords, uvec4(v,0,0,0));
	if(v!=r){
		for(int i=-1;i<2;i++){
			for(int j=-1;j<2;j++){
				imageStore(writeChange,
						   ivec2(mod(ivec2(
										 pixel_coords + ivec2(i,j)),
									 ivec2(SCREEN_WIDTH,SCREEN_HEIGHT)))
						   ,uvec4(1));
			}
		}
	}
}
