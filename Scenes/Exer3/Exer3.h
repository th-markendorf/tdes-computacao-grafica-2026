#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#include "Engine/CTextures.h"
#include "Engine/CTimer.h"
#include "Engine/CText.h"

#include "Engine/CPrimitives.h"


class Exer3 : public CSceneBase
{
public:
		Exer3();
		~Exer3();

		virtual void DrawScene(float deltaTime);
        virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

		// Casa montada à mão (VAO/VBO) com as coordenadas de textura do atlas
		void CreateHouse();
		void DrawHouse();
		void DestroyHouse();

		// Adiciona um quadrilátero (2 triângulos) nos dados da casa
		void AddQuad(glm::vec3 p0, glm::vec3 p1, glm::vec3 p2, glm::vec3 p3,
					 glm::vec2 t0, glm::vec2 t1, glm::vec2 t2, glm::vec2 t3);

		// Adiciona um triângulo nos dados da casa
		void AddTriangle(glm::vec3 p0, glm::vec3 p1, glm::vec3 p2,
						 glm::vec2 t0, glm::vec2 t1, glm::vec2 t2);

		// Desenha uma caixa de madeira
		void DrawCrate(glm::vec3 pos, float size, float angle = 0.0f);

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

	// Primitivas
	CPrimitives cube, plane;

	// Dados da casa
	GLuint houseVAO, houseVBO;
	std::vector<float> houseData;
	int houseVertexCount;
};
