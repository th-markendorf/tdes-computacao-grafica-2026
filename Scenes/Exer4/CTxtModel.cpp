#include "CTxtModel.h"
#include <fstream>
#include <sstream>


CTxtModel::CTxtModel()
{
	VAO = 0;
	VBO = 0;
	vertexCount = 0;
	bLoaded = false;
}

CTxtModel::~CTxtModel()
{
	Cleanup();
}


bool CTxtModel::Load(const char* filename)
{
	// Abre o arquivo
	std::ifstream file(filename);
	if (!file.is_open())
	{
		std::cout << "ERRO: nao foi possivel abrir o arquivo '" << filename << "'" << std::endl;
		return false;
	}

	// Lê o arquivo inteiro e troca as vírgulas por espaços
	// (assim os números podem ser lidos um a um com o operador >>)
	std::stringstream buffer;
	buffer << file.rdbuf();
	std::string text = buffer.str();

	for (char& c : text)
	{
		if (c == ',')
			c = ' ';
	}

	// Lê todos os números do arquivo
	std::vector<float> numbers;
	std::stringstream stream(text);
	float value;
	while (stream >> value)
		numbers.push_back(value);

	// Cada vértice tem 5 números: x, y, z, s, t
	int numVertices = (int)numbers.size() / 5;

	// Cada triângulo tem 3 vértices
	int numTriangles = numVertices / 3;

	// Dados enviados para a GPU: posição (3) + normal (3) + coord. de textura (2)
	std::vector<float> data;

	for (int tri = 0; tri < numTriangles; tri++)
	{
		glm::vec3 pos[3];
		glm::vec2 tex[3];

		for (int v = 0; v < 3; v++)
		{
			int i = (tri * 3 + v) * 5;
			pos[v] = glm::vec3(numbers[i], numbers[i + 1], numbers[i + 2]);
			tex[v] = glm::vec2(numbers[i + 3], numbers[i + 4]);
		}

		// O arquivo não tem normais: calcula a normal da face com o produto vetorial
		glm::vec3 normal = glm::cross(pos[1] - pos[0], pos[2] - pos[0]);
		if (glm::length(normal) > 0.0f)
			normal = glm::normalize(normal);

		for (int v = 0; v < 3; v++)
		{
			data.push_back(pos[v].x);
			data.push_back(pos[v].y);
			data.push_back(pos[v].z);
			data.push_back(normal.x);
			data.push_back(normal.y);
			data.push_back(normal.z);
			data.push_back(tex[v].s);
			data.push_back(tex[v].t);
		}
	}

	vertexCount = numTriangles * 3;

	std::cout << "Modelo '" << filename << "' carregado: " << numVertices << " vertices, " << numTriangles << " triangulos" << std::endl;

	// Cria o VAO e o VBO
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(), GL_STATIC_DRAW);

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

	bLoaded = true;
	return true;
}


void CTxtModel::Draw()
{
	if (!bLoaded)
		return;

	glBindVertexArray(VAO);
	glDrawArrays(GL_TRIANGLES, 0, vertexCount);
	glBindVertexArray(0);
}


void CTxtModel::Cleanup()
{
	if (!bLoaded)
		return;

	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	bLoaded = false;
}
