#version 460 core
layout(local_size_x = 32, local_size_y = 32, local_size_z = 1) in;
layout(rgba32f, binding = 1) uniform image2D new;
layout(rgba32f, binding = 0) uniform image2D previous;
uniform float time;
uniform vec2 mouse;
uniform vec2 resolution;

//this is borked
float rand(vec2 co){
    return fract(sin(dot(co,
						 mouse + 19.0
						 * vec2(12.9898, 78.233) ))
				 * time*17.0);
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

	if(rand(pixel_coords/resolution)<0.5){
		imageStore(new,pixel_coords,vec4(1,1,1,1));
	}else{
		imageStore(new,pixel_coords,vec4(0,0,0,0));
	}

    // if(s==3){
	// 	imageStore(new, pixel_coords, vec4(1,1,1,1));
    // } else if (s!=2) {
	// 	imageStore(new, pixel_coords, vec4(0,0,0,0));
	// } else {
	// 	imageStore(new, pixel_coords, pixel.rrrr);
	// }
}

//TODO automate creation of
