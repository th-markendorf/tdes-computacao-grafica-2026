#pragma once
#include <GL/glew.h>
#include "Engine/Defines.h"


// Loader de modelos no formato do arquivo Casa.txt
//
// Formato do arquivo: cada vértice ocupa 2 linhas
//     x, y, z,      <- posição
//     s, t,         <- coordenada de textura
// e cada 3 vértices formam um triângulo (os triângulos são separados por uma linha em branco).
class CTxtModel
{
public:
	CTxtModel();
	~CTxtModel();

	// Lê o arquivo e envia os dados para a GPU. Retorna false se não conseguir abrir o arquivo.
	bool Load(const char* filename);

	// Desenha o modelo
	void Draw();

	// Libera os dados da GPU
	void Cleanup();

	// Quantidade de triângulos lidos
	int GetTriangleCount() const { return vertexCount / 3; }

private:
	GLuint VAO, VBO;
	int vertexCount;
	bool bLoaded;
};
