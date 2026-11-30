#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"

#include "Engine/CPrimitives.h"


// Quantidade de flocos de neve
#define NUM_FLOCOS 300


class Exer1 : public CSceneBase
{
public:
		Exer1();
		~Exer1();

		virtual void DrawScene(float deltaTime);
        virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

		// Desenha uma árvore na posição e escala informadas
		void DrawTree(glm::vec3 pos, glm::vec3 size = glm::vec3(1.0f, 1.0f, 1.0f));

		// Desenha o boneco de neve balançando
		void DrawSnowman(glm::vec3 pos, float angle);

		// Desenha uma primitiva com uma cor
		void DrawPrimitive(CPrimitives& prim, glm::mat4 model, glm::vec4 color);

private:

	// Camera
	CCamera* pCamera;

	// Axis
	CGridAxis* pGridAxis;

	// Shader
	CShader* pShader;

	// Textures
	CTextures* pTextures;

	// Timer
	CTimer* pTimer;

	// Texto
	CText* pText;

	// Primitivas (tamanho 1, ajustadas com scale)
	CPrimitives sphere, cylinder, cone, plane;

	// Posição de cada floco de neve
	glm::vec3 flocos[NUM_FLOCOS];

	// Velocidade de queda da neve
	float snowSpeed;

	// Tempo do balanço do boneco de neve
	float swingTime;
};
