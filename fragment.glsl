#version 460 core
out vec4 FragColor;
uniform sampler2D screen;
in vec2 UVs;
void main()
{
	FragColor = texture(screen, UVs);


	// if(FragColor.x>1){
	// 	FragColor = vec4(1,0,0,1);
	// }
	// else if(FragColor.x==1){
	// 	FragColor = vec4(0,1,0,1);
	// }
	// else if(FragColor.x<1){
	// 	FragColor = vec4(0.2,.07,0,1);
	// }
}

//TODO automate creation of
