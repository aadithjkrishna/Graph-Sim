#version 460 core

out vec4 FragColor;

in vec3 color;
in vec2 TexCoords;

uniform sampler2D tex;

struct Material {
	vec3 color;
	float roughness;
};

void main() 
{
	//Material material;
	//material.color = vec3(0.0f, 1.0f, 0.0f);
	//material.roughness = 0.5f;
	//FragColor = vec4(material.color, 1.0);
	vec3 texCol = texture(tex, TexCoords).rgb;      
    FragColor = vec4(texCol, 1.0);
	//FragColor = vec4(color, 1.0);
}