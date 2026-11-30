#pragma once
#include "CSceneBase.h"
#include "Scenes/Exer1/Exer1.h"
#include "Scenes/Exer2/Exer2.h"
#include "Scenes/Exer3/Exer3.h"
#include "Scenes/Exer4/Exer4.h"

class CSceneManager : public CSceneBase
{
public:
	CSceneManager();
	~CSceneManager(void);
	void ChangeScene(unsigned int _uiCurrentScene);

	virtual void DrawScene(float deltaTime);
	virtual void ProcessSceneInput(class GLFWwindow* window, float deltaTime);


private:
	// Ponteiro para cenas do jogo
	CSceneBase* Scene;

	// ID da cena
	unsigned int uiCurrentScene;
	int iMenuCurrentScene;

	bool bWireframeMode;
	bool bVsyncEnabled;
};

