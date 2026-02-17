#include "editor.h"
#include "lab_m1/Tema1/Tema1.h"
#include "object2D.h"
#include "transform2D.h"
#include <iostream>

#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"

using namespace std;


bool Editor::selectBlock(float x, float y) {
	if (x >= cornerRect.x && x <= (cornerRect.x + widthRect) && y >= cornerRect.y && y <= (cornerRect.y + heightRect)) {
		return true;
	}
	return false;
}

bool Editor::insideOfGrid(float x, float y)
{
	if (x >= cornerBox2.x && x <= (cornerBox2.x + widthBox2) && y >= cornerBox2.y && y <= (cornerBox2.y + heightBox2)) {
		return true;
	}
	return false;
}

bool Editor::isConex() {
	
	int n = board.size();
	int m = board[0].size();

	int minX = m;
	int maxX = -1;
	int minY = n;
	int maxY = -1;

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			if (board[i][j]) {
				minX = min(minX, j);
				maxX = max(maxX, j);
				minY = min(minY, i);
				maxY = max(maxY, i);
			}
		}
	}

	if (maxX == -1) {
		return false;
	}

	if (maxY - minY + 1 > maxX - minX + 1) {
		return false;
	}

	for (int i = minY; i <= maxY; i++) {
		for (int j = minX; j <= maxX; j++) {
			if (!board[i][j]) {
				return false;
			}
		}
	}

	return true;
}

glm::vec2 Editor::dimPallet() {
	int n = board.size();
	int m = board[0].size();

	int minX = m;
	int maxX = -1;
	int minY = n;
	int maxY = -1;


	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			if (board[i][j]) {
				minX = min(minX, j);
				maxX = max(maxX, j);
				minY = min(minY, i);
				maxY = max(maxY, i);
			}
		}
	}

	return glm::vec2(maxX - minX + 1, maxY - minY + 1);
}

bool Editor::startBreakout() {
	return startGame;
}

void Editor::mouseMove(int mouseX, int mouseY, glm::ivec2 initRes, glm::ivec2 currentRes)
{
	if (newRand) {
		float sceneX = mouseX * (float)initRes.x / currentRes.x;
		float sceneY = (currentRes.y - mouseY) * (float)initRes.y / currentRes.y;

		currentPos.x = sceneX - (cellSize * 1.5f) / 2;
		currentPos.y = sceneY - (cellSize * 1.5f) / 2;
	}
}

void Editor::btnRelease(int mouseX, int mouseY, int button, glm::ivec2 initRes, glm::ivec2 currentRes) {
	float sceneX = mouseX * (float)initRes.x / currentRes.x;
	float sceneY = (currentRes.y - mouseY) * (float)initRes.y / currentRes.y;

	if (button == 1 && newRand) {
		if (insideOfGrid(sceneX, sceneY) && nrSquars > 0) {

			glm::vec3 corner = startCell - glm::vec3(cellSize / 4, cellSize / 4, 0);

			for (int i = 0; i < 9; i++) {
				for (int j = 0; j < 17; j++) {
					if (sceneX >= cellsCoord[i][j].x && sceneX <= cellsCoord[i][j].x + cellSize * 1.5f &&
						sceneY >= cellsCoord[i][j].y && sceneY <= cellsCoord[i][j].y + cellSize * 1.5f) {

						finalPos.push_back(glm::vec3(corner.x + j * (cellSize * 1.5f), (corner.y + i * (cellSize * 1.5f)), 0));

						board[i][j] = true;
						putBlock = true;
						nrSquars--;
					}
				}
			}
			newRand = false;
		}
		else {
			putBlock = false;
			newRand = false;
		}
	}
}

void Editor::buttonPress(int button, int mouseX, int mouseY, glm::ivec2 initRes, glm::ivec2 currentRes)
{
	float sceneX = mouseX * (float)initRes.x / currentRes.x;
	float sceneY = (currentRes.y - mouseY) * (float)initRes.y / currentRes.y;

	if (button == 1) {
		if (selectBlock(sceneX, sceneY) && nrSquars > 0) {
			newRand = true;

			currentPos = glm::vec3(sceneX - (cellSize * 1.5f) / 2, sceneY - (cellSize * 1.5f) / 2, 0);
		}
		if (isGreen && sceneX >= cornerStartButton.x && sceneX <= (cornerStartButton.x + lengthGreenSquare)
			&& sceneY >= cornerStartButton.y && sceneY <= (cornerStartButton.y + lengthGreenSquare) ) {
			startGame = true;
		}
		
	}

	if (button == 2) {
		if (insideOfGrid(sceneX, sceneY)) {
			glm::vec3 corner = startCell - glm::vec3(cellSize / 4, cellSize / 4, 0);

			int cellX = round((sceneX - startCell.x - cellSize / 4) / (cellSize * 1.5f));
			int cellY = round((sceneY - startCell.y - cellSize / 4) / (cellSize * 1.5f));

			glm::vec3 cellCorner(corner.x + cellX * (cellSize * 1.5f), corner.y + cellY * (cellSize * 1.5f), 0);

			auto it = std::find(finalPos.begin(), finalPos.end(), cellCorner);

			if (it != finalPos.end()) {
				finalPos.erase(it);

				board[cellY][cellX] = false;
				nrSquars++;
			}
		}
	}
}

void Editor::initEditor(glm::ivec2 resolution)
{	
	newRand = false;
	putBlock = false;
	startGame = false;
	isGreen = false;

	board = std::vector<vector<bool>>(9, std::vector<bool>(17, false));

	currentPos = glm::vec3(0, 0, 0);
	
	widthRect = resolution.x / 5;
	heightRect = resolution.y / 4.5f;
	cornerRect = glm::vec3(resolution.x * 0.001f, heightRect * 1.5f, 0);

	rectangle = object2D::CreateRectangle("rectangle", cornerRect, widthRect, heightRect, glm::vec3(1, 0.278, 0));
	editor->AddMesh(rectangle);

	cornerBox1 = glm::vec3(widthRect + resolution.x * 0.001f, resolution.y * 0.01f, 0);

	box1 = object2D::CreateRectangle("box1", cornerBox1, (resolution.x - widthRect) * 0.98f, resolution.y * 0.98f, glm::vec3(1, 0.278, 0));
	editor->AddMesh(box1);

	widthBox2 = (resolution.x - widthRect) * 0.8f;
	heightBox2 = resolution.y * 0.7f;
	cornerBox2 = glm::vec3(resolution.x * 0.001f + widthRect + (resolution.x - widthRect) * 0.1f, resolution.y * 0.05f, 0);

	box2 = object2D::CreateRectangle("box2", cornerBox2, widthBox2, heightBox2, glm::vec3(0.286f, 0.557f, 0.878f));
	editor->AddMesh(box2);

	lengthGreenSquare = ((resolution.x - widthRect) * 0.98f) / 17;

	float space = resolution.y * 0.99f - resolution.y * 0.75f;

	greenStart = glm::vec3(widthRect + resolution.x * 0.001f + lengthGreenSquare / 2, space / 2 + resolution.y * (0.05f + 0.7f), 0);

	greenSquars = object2D::CreateSquars(greenStart, lengthGreenSquare, glm::vec3(0.012f, 0.878f, 0.627f), true);
	for (Mesh* i : greenSquars) {
		editor->AddMesh(i);
	}
	nrSquars = greenSquars.size();

	cornerStartButton = glm::vec3(greenStart.x + lengthGreenSquare * 15, greenStart.y, 0);

	startButton = object2D::CreateStartButton("startButton", cornerStartButton, lengthGreenSquare, glm::vec3(0.878f, 0.133f, 0.012f));
	editor->AddMesh(startButton);

	float l1 = widthBox2 / 26;
	float l2 = heightBox2 / 14;
	cellSize = min(l1, l2);

	float spaceX = (widthBox2 - 25 * cellSize) / 2;
	float spaceY = (heightBox2 - 13 * cellSize) / 2;

	startCell = cornerBox2 + glm::vec3(spaceX, spaceY, 0);

	grid = object2D::CreateGrid(startCell, cellSize, glm::vec3(0.62f, 0.8f, 0.82f), 9, 17);

	float lengthSolidBlock = cellSize * 1.5f;
	float space1 = (widthRect - lengthSolidBlock) / 2;
	float space2 = (heightRect - lengthSolidBlock) / 2;

	for (int i = 0; i < 9; i++) {
		for (int j = 0; j < 17; j++) {
			cellsCoord[i][j] = startCell - glm::vec3(cellSize / 4, cellSize / 4, 0) + glm::vec3(j * (cellSize * 1.5f), i * (cellSize * 1.5f), 0);
		}
	}
	
	glm::vec3 cornerSolidBlock(cornerRect.x + space1, cornerRect.y + space2, 0);

	solidBlock = object2D::CreateSolidBlock("solidBlock", cornerSolidBlock, lengthSolidBlock, glm::vec3(0.565f, 0.569f, 0.545f), glm::vec3(1, 1, 1));
	editor->AddMesh(solidBlock);

	newBlock = object2D::CreateSolidBlock("newBlock", glm::vec3(0, 0, 0), lengthSolidBlock, glm::vec3(0.565f, 0.569f, 0.545f), glm::vec3(1, 1, 1));
	editor->AddMesh(newBlock);
}

void Editor::updateEditor(Shader* shader)
{
	if (newRand) {
		modelMatrix = glm::mat3(1);
		modelMatrix *= transform2D::Translate(currentPos.x, currentPos.y);
		editor->DrawMesh(newBlock, shader, modelMatrix);
	}

	for (glm::vec3 i : finalPos) {
		modelMatrix = glm::mat3(1);
		modelMatrix *= transform2D::Translate(i.x, i.y);
		editor->DrawMesh(newBlock, shader, modelMatrix);
	}

	if (putBlock) {
		putBlock = false;
		newRand = false;
	}

	modelMatrix = glm::mat3(1);
	editor->DrawMesh(rectangle, shader, modelMatrix);

	modelMatrix = glm::mat3(1);
	editor->DrawMesh(box1, shader, modelMatrix);

	modelMatrix = glm::mat3(1);
	editor->DrawMesh(box2, shader, modelMatrix);

	for (int i = 0; i < nrSquars; i++) {
		modelMatrix = glm::mat3(1);
		editor->DrawMesh(greenSquars[i], shader, modelMatrix);
	}

	modelMatrix = glm::mat3(1);
	editor->DrawMesh(solidBlock, shader, modelMatrix);

	modelMatrix = glm::mat3(1);
	editor->DrawMesh(startButton, shader, modelMatrix);

	if (isConex() && nrSquars <= 10) {
		glm::vec3 green(0.012f, 0.878f, 0.627f);

		startButton = object2D::CreateStartButton("startButton", cornerStartButton, lengthGreenSquare, green);
		editor->AddMesh(startButton);

		isGreen = true;
	}
	else {
		glm::vec3 red(0.878f, 0.133f, 0.012f);

		startButton = object2D::CreateStartButton("startButton", cornerStartButton, lengthGreenSquare, red);
		editor->AddMesh(startButton);

		isGreen = false;
	}

	for (Mesh* i : grid) {
		modelMatrix = glm::mat3(1);
		editor->DrawMesh(i, shader, modelMatrix);
	}
}

