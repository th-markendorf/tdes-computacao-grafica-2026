#version 330 core

in vec3 Normal;
in vec2 TexCoord;

out vec4 FragColor;

uniform sampler2D Texture0;

// Direção da luz do sol (luz direcional)
uniform vec3 lightDir = vec3(-0.4, 1.0, 0.6);
uniform float ambientStrenght = 0.55;


void main()
{
	vec3 norm = normalize(Normal);

	// Se a face está sendo vista por trás (ex.: parte de baixo do telhado),
	// inverte a normal para ela continuar iluminada
	if (!gl_FrontFacing)
		norm = -norm;

	// Reflexão difusa: faces viradas para o sol ficam mais claras
	float diff = max(dot(norm, normalize(lightDir)), 0.0);
	float light = ambientStrenght + 0.5 * diff;

	vec4 texColor = texture(Texture0, TexCoord);
	FragColor = vec4(texColor.rgb * light, texColor.a);
}
