#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"

#include "Engine/CPrimitives.h"


// Quantidade de pilhas
#define NUM_PILHAS 5

// Quantidade máxima de cubos em cada pilha
#define MAX_CUBOS 10


class Exer2 : public CSceneBase
{
public:
		Exer2();
		~Exer2();

		virtual void DrawScene(float deltaTime);
        virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

		// Gera um cubo novo em uma pilha aleatória
		void AddCube();

		// Esvazia todas as pilhas (reinicia a simulação)
		void ResetSimulation();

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

	// Primitiva do cubo (tamanho 1)
	CPrimitives cube;

	// Quantidade de cubos em cada pilha
	int numCubos[NUM_PILHAS];

	// Cor de cada cubo de cada pilha
	glm::vec4 corCubo[NUM_PILHAS][MAX_CUBOS];

	// Distância entre as pilhas
	float espacoPilhas;

	// Tempo acumulado desde o último cubo gerado
	float tempoCubo;

	// Intervalo entre a geração de cubos (em segundos)
	float intervalo;

	// Quantas vezes a simulação já reiniciou
	int reinicios;
};
