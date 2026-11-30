#include "Exer1.h"


Exer1::Exer1()
{
	// Cria a câmera
	pCamera = NULL;
	pCamera = new CCamera(glm::vec3(0.0f, 3.0f, 12.0f));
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

	pShader->LoadShader("Primitives",
		"Scenes/Exer1/Primitives.vert",
		"Scenes/Exer1/Primitives.frag");


	// Cria o gerenciador de grid e axis
	pGridAxis = NULL;
	pGridAxis = new CGridAxis(50.0f);

	// Cria o gerenciador de texturas
	pTextures = NULL;
	pTextures = new CTextures();

	// Cria as primitivas (todas com tamanho 1, o tamanho final é dado pelo scale)
	sphere.generateSphere(1.0f);
	sphere.setupBuffers();

	cylinder.generateCylinder(1.0f, 1.0f);
	cylinder.setupBuffers();

	cone.generateCone(1.0f, 1.0f);
	cone.setupBuffers();

	plane.generatePlane(1.0f, 1.0f);
	plane.setupBuffers();

	// Posição inicial aleatória de cada floco de neve
	for (int i = 0; i < NUM_FLOCOS; i++)
	{
		flocos[i].x = -20.0f + 40.0f * ((float)rand() / RAND_MAX);
		flocos[i].y =   0.0f + 15.0f * ((float)rand() / RAND_MAX);
		flocos[i].z = -20.0f + 32.0f * ((float)rand() / RAND_MAX);
	}

	// Velocidade de queda da neve
	snowSpeed = 1.0f;

	// Tempo do balanço do boneco de neve
	swingTime = 0.0f;
}

Exer1::~Exer1()
{
	sphere.cleanup();
	cylinder.cleanup();
	cone.cleanup();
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

void Exer1::DrawScene(float deltaTime)
{
	// Update timer (must be called at start of frame)
	pTimer->Update();

	// Clear the color and depth buffers (céu preto da noite)
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Create transformations
	glm::mat4 projection = glm::perspective(glm::radians(pCamera->Zoom), ASPECT_RATIO, Z_NEAR, Z_FAR);
	glm::mat4 view = pCamera->GetViewMatrix();
	glm::mat4 model = glm::mat4(1.0f);

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//                               DESENHA OS OBJETOS DA CENA (INÍCIO)
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	pShader->Use("Primitives");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);
	pShader->SetVec3("viewPos", pCamera->Position);
	pShader->SetVec3("lightPos", glm::vec3(5.0f, 15.0f, 10.0f));

	// Desenha o chão de neve
	pShader->SetFloat("specularStrenght", 0.0f);
	model = glm::mat4(1.0f);
	model = glm::scale(model, glm::vec3(80.0f, 1.0f, 80.0f));
	DrawPrimitive(plane, model, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));

	// Desenha as árvores (posição, escala)
	pShader->SetFloat("specularStrenght", 0.2f);
	DrawTree(glm::vec3( -5.0f, 0.0f,   3.0f), glm::vec3(1.2f, 1.3f, 1.2f));
	DrawTree(glm::vec3( -9.0f, 0.0f,  -4.0f));
	DrawTree(glm::vec3( -2.0f, 0.0f,  -8.0f), glm::vec3(1.1f, 1.2f, 1.1f));
	DrawTree(glm::vec3(  4.0f, 0.0f, -10.0f), glm::vec3(1.3f, 1.4f, 1.3f));
	DrawTree(glm::vec3( 10.0f, 0.0f,  -5.0f));
	DrawTree(glm::vec3(-14.0f, 0.0f, -13.0f), glm::vec3(1.5f, 1.6f, 1.5f));
	DrawTree(glm::vec3( 13.0f, 0.0f, -15.0f), glm::vec3(1.4f, 1.5f, 1.4f));
	DrawTree(glm::vec3(  0.0f, 0.0f, -18.0f), glm::vec3(0.8f, 0.9f, 0.8f));

	// Balanço do boneco de neve: o ângulo vai de -22.5° a +22.5° (variação de 45°)
	swingTime += deltaTime;
	float swingAngle = 22.5f * sinf(swingTime * 2.0f);

	// Desenha o boneco de neve
	pShader->SetFloat("specularStrenght", 0.5f);
	DrawSnowman(glm::vec3(3.0f, 0.0f, 3.0f), swingAngle);

	// Desenha os flocos de neve caindo
	pShader->SetFloat("specularStrenght", 0.0f);
	for (int i = 0; i < NUM_FLOCOS; i++)
	{
		// Faz o floco cair e, quando chega no chão, volta para o alto
		flocos[i].y -= snowSpeed * deltaTime;
		if (flocos[i].y < 0.0f)
			flocos[i].y += 15.0f;

		model = glm::mat4(1.0f);
		model = glm::translate(model, flocos[i]);
		model = glm::scale(model, glm::vec3(0.04f));
		DrawPrimitive(sphere, model, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
	}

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

	pText->RenderText(std::string("Exercicio 1 - Boneco de neve   [1] [2] [3] [4] Troca de exercicio"), 5.0f, SCR_HEIGHT - 25.0f, 0.4f);
	pText->RenderText(std::format("Angulo do boneco: {0:.1f} graus", swingAngle), 5.0f, 60.0f, 0.3f);
	pText->RenderText(std::format("CamPosition\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Position.x, pCamera->Position.y, pCamera->Position.z), 5.0f, 40.0f, 0.3f);
	pText->RenderText(std::format("FPS: {0:.0f}\tDeltatime: {1:.2f}ms\tTimer: {2:.2f}s", pTimer->GetFPS(), pTimer->GetDeltaTime(), pTimer->GetTime() / 1000), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}


void Exer1::ProcessSceneInput(GLFWwindow* window, float deltaTime)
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


void Exer1::DrawPrimitive(CPrimitives& prim, glm::mat4 model, glm::vec4 color)
{
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", color);
	prim.render();
}


// Desenha uma árvore
// pos:  posição da base do tronco (no chão)
// size: escala da árvore em x, y e z
void Exer1::DrawTree(glm::vec3 pos, glm::vec3 size)
{
	// Matriz da árvore inteira: posição e escala
	glm::mat4 tree = glm::mat4(1.0f);
	tree = glm::translate(tree, pos);
	tree = glm::scale(tree, size);

	glm::mat4 model;

	// Tronco (cilindro laranja)
	model = glm::translate(tree, glm::vec3(0.0f, 1.0f, 0.0f));
	model = glm::scale(model, glm::vec3(0.3f, 2.0f, 0.3f));
	DrawPrimitive(cylinder, model, glm::vec4(1.0f, 0.45f, 0.05f, 1.0f));

	// Copa de baixo (cone verde escuro)
	model = glm::translate(tree, glm::vec3(0.0f, 3.5f, 0.0f));
	model = glm::scale(model, glm::vec3(2.0f, 3.0f, 2.0f));
	DrawPrimitive(cone, model, glm::vec4(0.0f, 0.55f, 0.0f, 1.0f));

	// Copa do meio
	model = glm::translate(tree, glm::vec3(0.0f, 4.8f, 0.0f));
	model = glm::scale(model, glm::vec3(1.6f, 2.6f, 1.6f));
	DrawPrimitive(cone, model, glm::vec4(0.0f, 0.7f, 0.0f, 1.0f));

	// Copa de cima
	model = glm::translate(tree, glm::vec3(0.0f, 6.0f, 0.0f));
	model = glm::scale(model, glm::vec3(1.2f, 2.2f, 1.2f));
	DrawPrimitive(cone, model, glm::vec4(0.1f, 0.85f, 0.1f, 1.0f));
}


// Desenha o boneco de neve
// pos:   posição da base do boneco (no chão)
// angle: ângulo do balanço em graus (gira em torno do eixo Z, a partir da base)
void Exer1::DrawSnowman(glm::vec3 pos, float angle)
{
	// Matriz do boneco inteiro: posição + balanço
	// (a rotação é feita na base, então o boneco balança "apoiado" no chão)
	glm::mat4 body = glm::mat4(1.0f);
	body = glm::translate(body, pos);
	body = glm::rotate(body, glm::radians(angle), glm::vec3(0.0f, 0.0f, 1.0f));

	glm::mat4 model;
	glm::vec4 white = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
	glm::vec4 black = glm::vec4(0.05f, 0.05f, 0.05f, 1.0f);
	glm::vec4 red   = glm::vec4(0.9f, 0.0f, 0.0f, 1.0f);
	glm::vec4 blue  = glm::vec4(0.2f, 0.2f, 1.0f, 1.0f);

	// Corpo (esfera de baixo)
	model = glm::translate(body, glm::vec3(0.0f, 1.0f, 0.0f));
	model = glm::scale(model, glm::vec3(1.0f));
	DrawPrimitive(sphere, model, white);

	// Tronco (esfera do meio)
	model = glm::translate(body, glm::vec3(0.0f, 2.45f, 0.0f));
	model = glm::scale(model, glm::vec3(0.7f));
	DrawPrimitive(sphere, model, white);

	// Cabeça
	model = glm::translate(body, glm::vec3(0.0f, 3.5f, 0.0f));
	model = glm::scale(model, glm::vec3(0.5f));
	DrawPrimitive(sphere, model, white);

	// Botões vermelhos
	model = glm::translate(body, glm::vec3(0.0f, 2.65f, 0.66f));
	model = glm::scale(model, glm::vec3(0.08f));
	DrawPrimitive(sphere, model, red);

	model = glm::translate(body, glm::vec3(0.0f, 2.3f, 0.69f));
	model = glm::scale(model, glm::vec3(0.08f));
	DrawPrimitive(sphere, model, red);

	// Olhos
	model = glm::translate(body, glm::vec3(-0.17f, 3.62f, 0.44f));
	model = glm::scale(model, glm::vec3(0.07f));
	DrawPrimitive(sphere, model, black);

	model = glm::translate(body, glm::vec3(0.17f, 3.62f, 0.44f));
	model = glm::scale(model, glm::vec3(0.07f));
	DrawPrimitive(sphere, model, black);

	// Nariz de cenoura (cone deitado apontando para frente)
	model = glm::translate(body, glm::vec3(0.0f, 3.48f, 0.65f));
	model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	model = glm::scale(model, glm::vec3(0.08f, 0.35f, 0.08f));
	DrawPrimitive(cone, model, glm::vec4(1.0f, 0.5f, 0.0f, 1.0f));

	// Aba do chapéu
	model = glm::translate(body, glm::vec3(0.0f, 3.95f, 0.0f));
	model = glm::scale(model, glm::vec3(0.6f, 0.06f, 0.6f));
	DrawPrimitive(cylinder, model, blue);

	// Copa do chapéu
	model = glm::translate(body, glm::vec3(0.0f, 4.25f, 0.0f));
	model = glm::scale(model, glm::vec3(0.38f, 0.6f, 0.38f));
	DrawPrimitive(cylinder, model, blue);
}
