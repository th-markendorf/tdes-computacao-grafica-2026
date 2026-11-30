#include "Exer3.h"


Exer3::Exer3()
{
	// Cria a câmera
	pCamera = NULL;
	pCamera = new CCamera(glm::vec3(2.0f, 3.5f, 19.0f));
	pCamera->MovementSpeed = 100.0f;

	// Cria o Timer
	pTimer = NULL;
	pTimer = new CTimer();
	pTimer->Init();

	// Cria gerenciador de impressão de texto na tela
	pText = NULL;
	pText = new CText();
	pText->InitTextManager();

	// Cria os shaders
	pShader = NULL;
	pShader = new CShader();
	pShader->LoadShader("Grid", "Scenes/Common/grid.vert", "Scenes/Common/grid.frag");
	pShader->LoadShader("Axis", "Scenes/Common/axis.vert", "Scenes/Common/axis.frag");
	pShader->LoadShader("Text2D", "Scenes/Common/Text2D.vert", "Scenes/Common/Text2D.frag");

	pShader->LoadShader("Textured",
		"Scenes/Exer3/Textured.vert",
		"Scenes/Exer3/Textured.frag");


	// Cria o gerenciador de grid e axis
	pGridAxis = NULL;
	pGridAxis = new CGridAxis(50.0f);

	// Cria o gerenciador de texturas (texturas da pasta Exer3)
	pTextures = NULL;
	pTextures = new CTextures();
	pTextures->LoadTextureAnisotropic(0, "Scenes/Exer3/CasaAtlas.jpg");
	pTextures->LoadTextureAnisotropic(1, "Scenes/Exer3/CRATE.BMP");
	pTextures->LoadTextureAnisotropic(2, "Scenes/Exer3/grama.bmp");

	// Cria as primitivas
	cube.generateCube(1.0f);
	cube.setupBuffers();

	plane.generatePlane(100.0f, 100.0f);
	plane.setupBuffers();

	// Monta a casa e envia para a GPU
	CreateHouse();
}

Exer3::~Exer3()
{
	DestroyHouse();
	cube.cleanup();
	plane.cleanup();

	if (pCamera)
	{
		delete pCamera;
		pCamera = NULL;
	}

	if (pShader)
	{
		delete pShader;
		pShader = NULL;
	}

	if (pGridAxis)
	{
		delete pGridAxis;
		pGridAxis = NULL;
	}

	if (pTextures)
	{
		delete pTextures;
		pTextures = NULL;
	}

	if (pTimer)
	{
		delete pTimer;
		pTimer = NULL;
	}

	if (pText)
	{
		delete pText;
		pText = NULL;
	}
}

void Exer3::DrawScene(float deltaTime)
{
	// Update timer (must be called at start of frame)
	pTimer->Update();

	// Clear the color and depth buffers
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Create transformations
	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();
	glm::mat4 model = glm::mat4(1.0f);

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//                               DESENHA OS OBJETOS DA CENA (INÍCIO)
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	pShader->Use("Textured");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);

	// Desenha o chão de grama (textura repetida 25 vezes)
	model = glm::mat4(1.0f);
	pShader->SetMat4("model", model);

	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(2);
	pShader->SetInt("Texture0", 0);

	pShader->SetFloat("fTileS", 25.0f);
	pShader->SetFloat("fTileT", 25.0f);
	plane.render();

	// As próximas texturas não repetem
	pShader->SetFloat("fTileS", 1.0f);
	pShader->SetFloat("fTileT", 1.0f);

	// Desenha a casa (todas as faces usam a mesma textura: o atlas)
	model = glm::mat4(1.0f);
	pShader->SetMat4("model", model);

	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(0);
	pShader->SetInt("Texture0", 0);

	DrawHouse();

	// Desenha as caixas de madeira
	glActiveTexture(GL_TEXTURE0);
	pTextures->ApplyTexture(1);
	pShader->SetInt("Texture0", 0);

	DrawCrate(glm::vec3(9.2f, 1.3f, 0.3f), 2.6f);			// caixa grande
	DrawCrate(glm::vec3(7.1f, 0.55f, 1.3f), 1.1f, 10.0f);	// caixa pequena (no chão)
	DrawCrate(glm::vec3(7.3f, 1.85f, 0.9f), 1.5f, -5.0f);	// caixa média (em cima da pequena)

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//                               DESENHA OS OBJETOS DA CENA (FIM)
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Draw text on the screen (disable depth test and use orthographic projection)
	glDisable(GL_DEPTH_TEST);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	projection = glm::ortho(0.0f, static_cast<float>(SCR_WIDTH), 0.0f, static_cast<float>(SCR_HEIGHT));

	pShader->Use("Text2D");
	pShader->SetMat4("projection", projection);
	pShader->SetVec3("textColor", 1.0f, 1.0f, 1.0f);

	pText->RenderText(std::string("Exercicio 3 - Casa com texturas   [1] [2] [3] [4] Troca de exercicio"), 5.0f, SCR_HEIGHT - 25.0f, 0.4f);
	pText->RenderText(std::format("CamPosition\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Position.x, pCamera->Position.y, pCamera->Position.z), 5.0f, 40.0f, 0.3f);
	pText->RenderText(std::format("FPS: {0:.0f}\tDeltatime: {1:.2f}ms\tTimer: {2:.2f}s", pTimer->GetFPS(), pTimer->GetDeltaTime(), pTimer->GetTime() / 1000), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}


void Exer3::ProcessSceneInput(GLFWwindow* window, float deltaTime)
{
	InputManager& input = InputManager::GetInstance();

	// Camera movement
	if (input.IsKeyPressed(GLFW_KEY_W))
		pCamera->ProcessKeyboard(FORWARD, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_S))
		pCamera->ProcessKeyboard(BACKWARD, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_A))
		pCamera->ProcessKeyboard(LEFT, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_D))
		pCamera->ProcessKeyboard(RIGHT, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_E))
		pCamera->ProcessKeyboard(UP, deltaTime);
	if (input.IsKeyPressed(GLFW_KEY_Q))
		pCamera->ProcessKeyboard(DOWN, deltaTime);

	// Increase/decrease movement speed
	if (input.IsKeyPressed(GLFW_KEY_LEFT_SHIFT))
		pCamera->MovementSpeed = SPEED_MULTIPLIER;
	else
		pCamera->MovementSpeed = SPEED;

	// Process mouse movement
	glm::vec2 mouseDelta = input.GetMouseDelta();
	if (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f)
	{
		pCamera->ProcessMouseMovement(mouseDelta.x, mouseDelta.y);
	}

	// Process scroll
	float scrollOffset = input.GetScrollOffset();
	if (scrollOffset != 0.0f)
	{
		pCamera->ProcessMouseScroll(scrollOffset);
	}
}


// Desenha uma caixa de madeira (cubo com a textura CRATE)
void Exer3::DrawCrate(glm::vec3 pos, float size, float angle)
{
	glm::mat4 model = glm::mat4(1.0f);
	model = glm::translate(model, pos);
	model = glm::rotate(model, glm::radians(angle), glm::vec3(0.0f, 1.0f, 0.0f));
	model = glm::scale(model, glm::vec3(size));
	pShader->SetMat4("model", model);
	cube.render();
}


// Adiciona um triângulo: cada vértice tem posição (x,y,z), normal (x,y,z) e coord. de textura (s,t)
void Exer3::AddTriangle(glm::vec3 p0, glm::vec3 p1, glm::vec3 p2,
						glm::vec2 t0, glm::vec2 t1, glm::vec2 t2)
{
	// Normal da face (produto vetorial de duas arestas)
	glm::vec3 n = glm::normalize(glm::cross(p1 - p0, p2 - p0));

	glm::vec3 p[3] = { p0, p1, p2 };
	glm::vec2 t[3] = { t0, t1, t2 };

	for (int i = 0; i < 3; i++)
	{
		houseData.push_back(p[i].x); houseData.push_back(p[i].y); houseData.push_back(p[i].z);
		houseData.push_back(n.x);    houseData.push_back(n.y);    houseData.push_back(n.z);
		houseData.push_back(t[i].s); houseData.push_back(t[i].t);
	}
}


// Adiciona um quadrilátero (p0, p1, p2, p3 em sentido anti-horário, vistos de fora)
void Exer3::AddQuad(glm::vec3 p0, glm::vec3 p1, glm::vec3 p2, glm::vec3 p3,
					glm::vec2 t0, glm::vec2 t1, glm::vec2 t2, glm::vec2 t3)
{
	AddTriangle(p0, p1, p2, t0, t1, t2);
	AddTriangle(p0, p2, p3, t0, t2, t3);
}


void Exer3::CreateHouse()
{
	// Medidas da casa
	float w = 5.0f;			// metade do comprimento (eixo X)
	float d = 2.5f;			// metade da profundidade (eixo Z)
	float h = 3.5f;			// altura das paredes
	float r = 5.2f;			// altura da cumeeira (topo do telhado)

	// Regiões do atlas CasaAtlas.jpg (coordenadas de textura de 0 a 1)
	//  - metade de baixo:          parede comprida com a janela
	//  - quadrado de cima/esquerda: parede com a porta
	//  - quadrado de cima/direita:  telhado
	float meio = 0.497f;	// limite da metade de baixo (um pouco antes de 0.5 para não pegar a outra região)

	///// Paredes //////////

	// Frente (+Z): parede comprida com a janela (espelhada para a janela ficar à esquerda)
	AddQuad(glm::vec3(-w, 0.0f, d), glm::vec3(w, 0.0f, d), glm::vec3(w, h, d), glm::vec3(-w, h, d),
			glm::vec2(1.0f, 0.0f), glm::vec2(0.0f, 0.0f), glm::vec2(0.0f, meio), glm::vec2(1.0f, meio));

	// Porta (um pouco à frente da parede para não brigar com ela no depth buffer)
	AddQuad(glm::vec3(0.8f, 0.0f, d + 0.01f), glm::vec3(2.0f, 0.0f, d + 0.01f), glm::vec3(2.0f, 2.4f, d + 0.01f), glm::vec3(0.8f, 2.4f, d + 0.01f),
			glm::vec2(0.197f, 0.503f), glm::vec2(0.342f, 0.503f), glm::vec2(0.342f, 0.787f), glm::vec2(0.197f, 0.787f));

	// Fundos (-Z): parede comprida
	AddQuad(glm::vec3(w, 0.0f, -d), glm::vec3(-w, 0.0f, -d), glm::vec3(-w, h, -d), glm::vec3(w, h, -d),
			glm::vec2(0.0f, 0.0f), glm::vec2(1.0f, 0.0f), glm::vec2(1.0f, meio), glm::vec2(0.0f, meio));

	// Lateral direita (+X): parte da parede sem janela
	AddQuad(glm::vec3(w, 0.0f, d), glm::vec3(w, 0.0f, -d), glm::vec3(w, h, -d), glm::vec3(w, h, d),
			glm::vec2(0.0f, 0.0f), glm::vec2(0.5f, 0.0f), glm::vec2(0.5f, meio), glm::vec2(0.0f, meio));

	// Lateral esquerda (-X): parte da parede com a janela
	AddQuad(glm::vec3(-w, 0.0f, -d), glm::vec3(-w, 0.0f, d), glm::vec3(-w, h, d), glm::vec3(-w, h, -d),
			glm::vec2(0.5f, 0.0f), glm::vec2(1.0f, 0.0f), glm::vec2(1.0f, meio), glm::vec2(0.5f, meio));

	///// Oitões (triângulos das laterais embaixo do telhado) //////////
	AddTriangle(glm::vec3(w, h, d), glm::vec3(w, h, -d), glm::vec3(w, r, 0.0f),
				glm::vec2(0.0f, 0.3f), glm::vec2(0.5f, 0.3f), glm::vec2(0.25f, meio));

	AddTriangle(glm::vec3(-w, h, -d), glm::vec3(-w, h, d), glm::vec3(-w, r, 0.0f),
				glm::vec2(0.0f, 0.3f), glm::vec2(0.5f, 0.3f), glm::vec2(0.25f, meio));

	///// Telhado //////////
	// O telhado passa um pouco das paredes (beiral)
	float beiralX = 0.6f;
	float fator = 1.24f;							// quanto o telhado desce além da parede
	float zBeiral = d * fator;						// Z da ponta do telhado
	float yBeiral = r - (r - h) * fator;			// Y da ponta do telhado

	// Cada água do telhado é dividida em 3 partes para as telhas não ficarem esticadas
	int partes = 3;
	float x0Telhado = -(w + beiralX);
	float larguraParte = 2.0f * (w + beiralX) / partes;

	glm::vec2 telhaA = glm::vec2(0.503f, 0.503f);
	glm::vec2 telhaB = glm::vec2(0.997f, 0.503f);
	glm::vec2 telhaC = glm::vec2(0.997f, 0.997f);
	glm::vec2 telhaD = glm::vec2(0.503f, 0.997f);

	for (int i = 0; i < partes; i++)
	{
		float x0 = x0Telhado + i * larguraParte;
		float x1 = x0 + larguraParte;

		// Água da frente
		AddQuad(glm::vec3(x0, yBeiral, zBeiral), glm::vec3(x1, yBeiral, zBeiral), glm::vec3(x1, r, 0.0f), glm::vec3(x0, r, 0.0f),
				telhaA, telhaB, telhaC, telhaD);

		// Água de trás
		AddQuad(glm::vec3(x1, yBeiral, -zBeiral), glm::vec3(x0, yBeiral, -zBeiral), glm::vec3(x0, r, 0.0f), glm::vec3(x1, r, 0.0f),
				telhaA, telhaB, telhaC, telhaD);
	}

	// Cada vértice tem 8 floats
	houseVertexCount = (int)houseData.size() / 8;

	// Cria o VAO e o VBO
	glGenVertexArrays(1, &houseVAO);
	glGenBuffers(1, &houseVBO);

	glBindVertexArray(houseVAO);
	glBindBuffer(GL_ARRAY_BUFFER, houseVBO);
	glBufferData(GL_ARRAY_BUFFER, houseData.size() * sizeof(float), houseData.data(), GL_STATIC_DRAW);

	int stride = 8 * sizeof(float);

	// Atributo 0: Posição
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
	glEnableVertexAttribArray(0);

	// Atributo 1: Normal
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	// Atributo 2: Coordenada de textura
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	glBindVertexArray(0);
}

void Exer3::DrawHouse()
{
	glBindVertexArray(houseVAO);
	glDrawArrays(GL_TRIANGLES, 0, houseVertexCount);
	glBindVertexArray(0);
}

void Exer3::DestroyHouse()
{
	glDeleteVertexArrays(1, &houseVAO);
	glDeleteBuffers(1, &houseVBO);
}
