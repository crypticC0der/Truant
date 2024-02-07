#version 460 core
layout(local_size_x = 32, local_size_y = 30, local_size_z = 1) in;
layout(rgba32f, binding = 1) uniform image2D new;
layout(rgba32f, binding = 0) uniform image2D previous;
uniform float time;
uniform vec2 mouse;
uniform vec2 resolution;
const int SCREEN_WIDTH = 1920;
const int SCREEN_HEIGHT = 1080;

const float p=0.01;
const float f=0.001;
int calls=0;

float rand(vec2 co){
	calls+=1;
    return fract(sin(float(dot(co + calls,
							 dvec2(sqrt(time/10)+7.274,
								  78.233))))
				 * (calls+64.236));
}

int ReadFromImage(ivec2 coords){
	return int(imageLoad(previous, ivec2(mod(coords,ivec2(SCREEN_WIDTH,SCREEN_HEIGHT)))).r);
}

float moore(int state,ivec2 coords){
	float s=0;
	int v=0;
	for(int i=-1;i<2;i++){
		for(int j=-1;j<2;j++){
			if(i!=0 || j !=0){
				v=ReadFromImage(coords+ivec2(i,j));
				if (v==state) s+=1;
			}
		}
	}
	return s;
}

void main()
{
	ivec2 pixel_coords = ivec2(gl_GlobalInvocationID.xy);
	vec4 pixel = imageLoad(previous, pixel_coords);

	float randy = rand(pixel_coords);
	int v=int(pixel.x);
	switch(int(pixel.x)){
		case 0:
			v = randy<p ? 1 : v;
			break;
		case 1:
			v = (randy < f) ? 2 : v;
			v = moore(2,pixel_coords) > 0 ? 2 : v;
			break;
		case 2:
			v=0;
			break;
	}
	imageStore(new,pixel_coords,vec4(v));

    // if(s==3){
	// 	imageStore(new, pixel_coords, vec4(1,1,1,1));
    // } else if (s!=2) {
	// 	imageStore(new, pixel_coords, vec4(0,0,0,0));
	// } else {
	// 	imageStore(new, pixel_coords, pixel.rrrr);
	// }

}

//TODO automate creation of
