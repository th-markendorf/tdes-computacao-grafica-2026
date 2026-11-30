#include "Exer2.h"
#include <ctime>


Exer2::Exer2()
{
	// Cria a câmera
	pCamera = NULL;
	pCamera = new CCamera(glm::vec3(0.0f, 5.0f, 19.0f));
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
		"Scenes/Exer2/Primitives.vert",
		"Scenes/Exer2/Primitives.frag");


	// Cria o gerenciador de grid e axis
	pGridAxis = NULL;
	pGridAxis = new CGridAxis(50.0f);

	// Cria o gerenciador de texturas
	pTextures = NULL;
	pTextures = new CTextures();

	// Cria o cubo com tamanho 1
	cube.generateCube(1.0f);
	cube.setupBuffers();

	// Inicializa o gerador de números aleatórios
	srand((unsigned int)time(NULL));

	// Distância entre o centro de uma pilha e a próxima
	espacoPilhas = 1.5f;

	// Um cubo novo a cada 1 segundo
	intervalo = 1.0f;
	tempoCubo = 0.0f;

	reinicios = 0;

	// Começa com todas as pilhas vazias
	ResetSimulation();
}

Exer2::~Exer2()
{
	cube.cleanup();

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


// Esvazia todas as pilhas
void Exer2::ResetSimulation()
{
	for (int i = 0; i < NUM_PILHAS; i++)
		numCubos[i] = 0;
}


// Gera um cubo novo com cor aleatória em uma pilha aleatória
void Exer2::AddCube()
{
	// Lista das pilhas que ainda têm espaço
	int pilhasLivres[NUM_PILHAS];
	int qtdLivres = 0;

	for (int i = 0; i < NUM_PILHAS; i++)
	{
		if (numCubos[i] < MAX_CUBOS)
		{
			pilhasLivres[qtdLivres] = i;
			qtdLivres++;
		}
	}

	// Todas as pilhas estão completas: reinicia a simulação
	if (qtdLivres == 0)
	{
		ResetSimulation();
		reinicios++;
		return;
	}

	// Sorteia uma das pilhas livres
	int pilha = pilhasLivres[rand() % qtdLivres];

	// Cor aleatória (valores de 0 a 1 em R, G e B)
	glm::vec4 cor = glm::vec4((float)rand() / RAND_MAX,
							  (float)rand() / RAND_MAX,
							  (float)rand() / RAND_MAX,
							  1.0f);

	// O cubo novo fica exatamente em cima do último cubo da pilha
	corCubo[pilha][numCubos[pilha]] = cor;
	numCubos[pilha]++;
}


void Exer2::DrawScene(float deltaTime)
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

	// A cada 1 segundo gera um cubo novo
	tempoCubo += deltaTime;
	if (tempoCubo >= intervalo)
	{
		tempoCubo -= intervalo;
		AddCube();
	}

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//                               DESENHA OS OBJETOS DA CENA (INÍCIO)
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	pShader->Use("Primitives");
	pShader->SetMat4("projection", projection);
	pShader->SetMat4("view", view);
	pShader->SetVec3("viewPos", pCamera->Position);
	pShader->SetVec3("lightPos", glm::vec3(6.0f, 12.0f, 14.0f));
	pShader->SetFloat("specularStrenght", 0.3f);

	// Largura total ocupada pelas pilhas
	float meioPilhas = (NUM_PILHAS - 1) * espacoPilhas / 2.0f;
	glm::vec4 cinza = glm::vec4(0.5f, 0.5f, 0.5f, 1.0f);

	// Desenha a base cinza
	model = glm::mat4(1.0f);
	model = glm::translate(model, glm::vec3(0.0f, -0.15f, 0.0f));
	model = glm::scale(model, glm::vec3(2.0f * meioPilhas + 2.3f, 0.3f, 1.4f));
	DrawPrimitive(cube, model, cinza);

	// Desenha as colunas cinzas das laterais
	for (int lado = -1; lado <= 1; lado += 2)
	{
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(lado * (meioPilhas + 1.0f), MAX_CUBOS / 2.0f, 0.0f));
		model = glm::scale(model, glm::vec3(0.3f, MAX_CUBOS + 0.6f, 1.4f));
		DrawPrimitive(cube, model, cinza);
	}

	// Desenha os cubos de cada pilha
	for (int i = 0; i < NUM_PILHAS; i++)
	{
		// Posição X da pilha
		float x = -meioPilhas + i * espacoPilhas;

		for (int j = 0; j < numCubos[i]; j++)
		{
			// O cubo j fica em cima do cubo j-1 (cubo de tamanho 1: y = 0.5, 1.5, 2.5 ...)
			model = glm::mat4(1.0f);
			model = glm::translate(model, glm::vec3(x, 0.5f + j * 1.0f, 0.0f));
			DrawPrimitive(cube, model, corCubo[i][j]);
		}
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

	pText->RenderText(std::string("Exercicio 2 - Empilhamento de cubos   [1] [2] [3] [4] Troca de exercicio"), 5.0f, SCR_HEIGHT - 25.0f, 0.4f);
	pText->RenderText(std::format("Pilhas: {0} {1} {2} {3} {4}   (maximo {5} por pilha)", numCubos[0], numCubos[1], numCubos[2], numCubos[3], numCubos[4], MAX_CUBOS), 5.0f, 80.0f, 0.3f);
	pText->RenderText(std::format("Reinicios: {0}   [R] Reiniciar", reinicios), 5.0f, 60.0f, 0.3f);
	pText->RenderText(std::format("CamPosition\tx: {0:.2f} \t y: {1:.2f} \t z: {2:.2f}", pCamera->Position.x, pCamera->Position.y, pCamera->Position.z), 5.0f, 40.0f, 0.3f);
	pText->RenderText(std::format("FPS: {0:.0f}\tDeltatime: {1:.2f}ms\tTimer: {2:.2f}s", pTimer->GetFPS(), pTimer->GetDeltaTime(), pTimer->GetTime() / 1000), 5.0f, 10.0f, 0.3f);
	glEnable(GL_DEPTH_TEST);
}


void Exer2::ProcessSceneInput(GLFWwindow* window, float deltaTime)
{
	InputManager& input = InputManager::GetInstance();

	// Reinicia a simulação manualmente
	if (input.IsKeyJustPressed(GLFW_KEY_R))
	{
		ResetSimulation();
		tempoCubo = 0.0f;
	}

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


void Exer2::DrawPrimitive(CPrimitives& prim, glm::mat4 model, glm::vec4 color)
{
	pShader->SetMat4("model", model);
	pShader->SetVec4("Color", color);
	prim.render();
}
