#version 330 core

out vec4 FragColor;

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoord;

// Cor da primitiva
uniform vec4 Color = vec4(1.0, 1.0, 1.0, 1.0);

// Iluminação
uniform vec3 lightPos = vec3(5.0, 15.0, 10.0);
uniform vec3 viewPos;
uniform vec3 lightColor = vec3(1.0, 1.0, 1.0);
uniform float ambientStrenght = 0.35;
uniform float specularStrenght = 0.5;

void main()
{
	///// Reflexão Ambiente  //////////
	vec3 ambient = ambientStrenght * lightColor;

	///// Reflexão Difusa  //////////
	vec3 norm = normalize(Normal);
	vec3 lightDir = normalize(lightPos - FragPos);
	float diff = max(dot(norm, lightDir), 0.0);
	vec3 diffuse = diff * lightColor;

	///// Reflexão Especular  //////////
	vec3 viewDir = normalize(viewPos - FragPos);
	vec3 reflectDir = reflect(-lightDir, norm);
	float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
	vec3 specular = specularStrenght * spec * lightColor;

	// Cor final: cor da primitiva iluminada + brilho
	FragColor = vec4(Color.rgb * (ambient + diffuse) + specular, Color.a);
}
