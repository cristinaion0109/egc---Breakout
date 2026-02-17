#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "core/gpu/shader.h"
#include "utils/glm_utils.h"

namespace m1 {
	class Tema1;
}


class Editor
{
public:
	Editor(m1::Tema1* editor) : editor(editor) {};

	void initEditor(glm::ivec2 resolution);
	void updateEditor(Shader* shader);
	bool selectBlock(float x, float y);
	void buttonPress(int button, int mouseX, int mouseY, glm::ivec2 initRes, glm::ivec2 currentRes);
	void mouseMove(int deltaX, int deltaY, glm::ivec2 initRes, glm::ivec2 currentRes);
	void btnRelease(int mouseX, int mouseY, int button, glm::ivec2 initRes, glm::ivec2 currentRes);
	bool insideOfGrid(float x, float y);
	bool isConex();
	bool startBreakout();
	glm::vec2 dimPallet();

private:
	m1::Tema1* editor;

	glm::vec3 cornerRect;
	Mesh* rectangle;
	glm::vec3 cornerBox1;
	Mesh* box1;
	glm::vec3 cornerBox2;
	float widthBox2, heightBox2;
	Mesh* box2;
	std::vector<Mesh* > greenSquars;
	Mesh* startButton;
	glm::vec3 cornerStartButton;
	float cellSize;
	glm::vec3 startCell;
	std::vector<Mesh* > grid;
	Mesh* solidBlock;
	Mesh* newBlock;

	bool newRand;
	glm::vec3 currentPos;
	glm::mat3 modelMatrix;
	float widthRect, heightRect;
	glm::vec3 greenStart;
	float lengthGreenSquare;
	std::vector<glm::vec3> finalPos;
	std::vector<glm::vec3> blocksPos;
	bool putBlock;
	bool startGame;
	bool isGreen;
	std::vector<std::vector<bool>> board;
	int nrSquars;
	glm::vec3 cellsCoord[9][17];
};
