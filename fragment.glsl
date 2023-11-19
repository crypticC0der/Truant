#version 460 core
out vec4 FragColor;
uniform sampler2D screen;
uniform int frame;
in vec2 UVs;
void main()
{
	FragColor = texture(screen, UVs);
}

//TODO automate creation of
