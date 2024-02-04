#version 460 core
layout(local_size_x = 30, local_size_y = 30, local_size_z = 1) in;
layout(rgba32f, binding = 1) uniform image2D new;
layout(rgba32f, binding = 0) uniform image2D previous;
uniform float time;
uniform vec2 mouse;
uniform vec2 resolution;
const int SCREEN_WIDTH = 1920;
const int SCREEN_HEIGHT = 1080;

int calls=0;
float rand(vec2 co){
	calls+=1;
    return fract(sin(dot(co + calls,
						 vec2(time+7.274,
							  0.08317*mouse.y + 0.031873*mouse.x + 78.233) ))
				 * (calls+64.236));
}

float moore(int state,ivec2 coords){
    float s=0;
    float v=0;
    for(int i=-1;i<2;i++){
		for(int j=-1;j<2;j++){
			if(i!=0 || j !=0){
				ivec2 get = ivec2(mod(coords + ivec2(i,j),ivec2(imageSize(previous))));
                v=imageLoad(previous,get).r;
                if (v==state) s+=1;
			}
		}
    }
	return s;
}

float neumann(int state,ivec2 coords){
    float s=0;
    float v=0;
    for(int i=-1;i<2;i+=2){
		ivec2 get = ivec2(mod(coords + ivec2(i,0),ivec2(imageSize(previous))));
		v=imageLoad(previous,get).r;
		if (v==state) s+=1;
		get = ivec2(mod(coords + ivec2(0,i),ivec2(imageSize(previous))));
		v=imageLoad(previous,get).r;
		if (v==state) s+=1;
    }
	return s;
}

void main()
{
	ivec2 pixel_coords = ivec2(gl_GlobalInvocationID.xy);
	float r = imageLoad(previous, pixel_coords).r;
	float v=r;
	switch(int(r)){
		case 0:
			if(rand(pixel_coords) < 0.001f){
				v=1;
			}
			break;
		case 1:
			float n = moore(2,pixel_coords);
			if(rand(pixel_coords)<0.00001f){
				v=2;
			}
			if(n>0){
				v=2;
			}
			break;
		case 2:
			v=0;
	}
	imageStore(new, pixel_coords, vec4(v));
}
