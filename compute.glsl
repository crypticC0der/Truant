#version 460 core
layout(local_size_x = 32, local_size_y = 32, local_size_z = 1) in;
layout(rgba32f, binding = 1) uniform image2D new;
layout(rgba32f, binding = 0) uniform image2D previous;
uniform float time;
uniform vec2 mouse;
uniform vec2 resolution;

int calls=0;

float rand(vec2 co){
	calls+=1;
    return fract(sin(dot(co + calls,
						 vec2(time+7.274, .8317*mouse.y + 3.1873*mouse.x + 78.233) ))
				 * (calls+7364.236));
}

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

		imageStore(new,pixel_coords,vec4(rand(pixel_coords/resolution),
										 rand(pixel_coords/resolution),
										 rand(pixel_coords/resolution),
										 rand(pixel_coords/resolution)));

    // if(s==3){
	// 	imageStore(new, pixel_coords, vec4(1,1,1,1));
    // } else if (s!=2) {
	// 	imageStore(new, pixel_coords, vec4(0,0,0,0));
	// } else {
	// 	imageStore(new, pixel_coords, pixel.rrrr);
	// }
}

//TODO automate creation of
