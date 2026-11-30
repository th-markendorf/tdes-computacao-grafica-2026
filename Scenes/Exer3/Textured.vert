#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

// Repetição da textura (Tile Texture)
uniform float fTileS = 1.0f;
uniform float fTileT = 1.0f;

out vec3 Normal;
out vec2 TexCoord;


void main()
{
	// Normal no espaço do mundo
	Normal = mat3(transpose(inverse(model))) * aNormal;

	// Tile Texture
	TexCoord = vec2(aTexCoord.s * fTileS, aTexCoord.t * fTileT);

	gl_Position = projection * view * model * vec4(aPos, 1.0);
}
