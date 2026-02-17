#include "game.h"
#include "lab_m1/Tema1/Tema1.h"
#include "lab_m1/Tema1/object2D.h"
#include "lab_m1/Tema1/transform2D.h"


#include <iostream>
#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"

using namespace std;

std::vector<glm::vec3> colors = { glm::vec3(1, 0.157f, 0), glm::vec3(1, 0.667f, 0), glm::vec3(0.957, 1, 0),
								glm::vec3(0.408f, 0.91f, 0.416f), glm::vec3(0.408f, 0.91f, 0.898f) };



void Game::generateBricks(glm::ivec2 resolution) {
	space = resolution.x * 0.003f;

	widthBrick = (resolution.x - space * 11) / 12;

	heightBrick = resolution.y * 0.05f;

	float startY = resolution.y * 0.65f;

	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 12; j++) {
			mat[i][j].active = true;
			mat[i][j].strength = i + 1;
			mat[i][j].width = widthBrick;
			mat[i][j].height = heightBrick;
			mat[i][j].pos = glm::vec3(j * (widthBrick + space), startY + i * (heightBrick + space), 0);
		}
	}

	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 12; j++) {
			std::string name = "brick" + std::to_string(i) + std::to_string(j);

			Mesh* brick = object2D::CreateRectangle(name, mat[i][j].pos, mat[i][j].width, mat[i][j].height, colors[5 - mat[i][j].strength], true);
			game->AddMesh(brick);
			bricks.push_back(brick);
		}
	}
}

void Game::updateBricks(Shader* shader, float deltaTimeSeconds) {
	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 12; j++) {
			modelMatrix = glm::mat3(1);

			if (mat[i][j].destroying) {
				mat[i][j].scale -= deltaTimeSeconds * 2.0f;

				if (mat[i][j].scale <= 0.05f) {
					mat[i][j].active = false;
					continue;
				}

				float cx = mat[i][j].pos.x + mat[i][j].width / 2;
				float cy = mat[i][j].pos.y + mat[i][j].height / 2;

				modelMatrix *= transform2D::Translate(cx, cy);
				modelMatrix *= transform2D::Scale(mat[i][j].scale, mat[i][j].scale);
				modelMatrix *= transform2D::Translate(-cx, -cy);
			}

			game->DrawMesh(bricks[i * 12 + j], shader, modelMatrix);
		}
	}
}

void Game::keyPress(int key) {
	if (key == GLFW_KEY_LEFT) {
		left = true;
	}

	if (key == GLFW_KEY_RIGHT) {
		right = true;
	}

	if (key == GLFW_KEY_SPACE) {
		start = true;
	}
}

void Game::keyRelease(int key) {
	if (key == GLFW_KEY_LEFT) {
		left = false;
	}

	if (key == GLFW_KEY_RIGHT) {
		right = false;
	}
}

int Game::getScore() {
	return score;
}

bool Game::getShake() {
	return shake;
}

void Game::setShake(bool shake) {
	this->shake = shake;
}

void Game::startBall(float deltaTimeSeconds) {
	if (start) {
		posBall.x += ballDir.x * ballSpeed * deltaTimeSeconds;
		posBall.y += ballDir.y * ballSpeed * deltaTimeSeconds;
	}
}

void Game::wallCollision(glm::ivec2 resolution) {
	if (posBall.x - radius <= 0 || posBall.x + radius >= resolution.x) {
		ballDir.x *= -1;
	}

	if (posBall.y + radius >= resolution.y) {
		ballDir.y *= -1;
	}
}

void Game::palletCollision() {
	float palletLeft = blocksPos[0][0].x;
	float palletRight = blocksPos[0][dimX - 1].x + widthBrick / 2;
	float palletBottom = blocksPos[0][0].y;
	float palletTop = blocksPos[dimY - 1][0].y + widthBrick / 2;

	bool nearVertical = posBall.y >= palletBottom && posBall.y <= palletTop;

	if (nearVertical && posBall.x + radius >= palletLeft && posBall.x < palletLeft) {
		ballDir.x *= -1;
		return;
	}

	if (nearVertical && posBall.x - radius <= palletRight && posBall.x > palletRight) {
		ballDir.x *= -1;
		return;
	}

	if (posBall.y - radius <= palletTop &&
		posBall.y > palletBottom &&
		posBall.x >= palletLeft &&
		posBall.x <= palletRight &&
		ballDir.y < 0) {

		float palletCenter = (palletLeft + palletRight) / 2;

		float t = (posBall.x - palletCenter) / ((palletRight - palletLeft) / 2);

		float maxAngle = glm::radians(60.0f);

		float angle = t * maxAngle;

		ballDir.x = sin(angle);
		ballDir.y = cos(angle);
	}
}
void Game::brickCollision() {
	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 12; j++) {
			if (!mat[i][j].active || mat[i][j].destroying) {
				continue;
			}

			float brickMinX = mat[i][j].pos.x;
			float brickMinY = mat[i][j].pos.y;
			float brickMaxX = brickMinX + mat[i][j].width;
			float brickMaxY = brickMinY + mat[i][j].height;

			float closestX = max(brickMinX, min(posBall.x, brickMaxX));
			float closestY = max(brickMinY, min(posBall.y, brickMaxY));

			float dx = posBall.x - closestX;
			float dy = posBall.y - closestY;

			if (dx * dx + dy * dy < radius * radius) {
				mat[i][j].strength--;
				shake = true;

				if (mat[i][j].strength == 0) {
					mat[i][j].destroying = true;
					score++;
				}
				else {
					std::string name = "brick" + std::to_string(i) + std::to_string(j);
					bricks[i * 12 + j] = object2D::CreateRectangle(name, mat[i][j].pos, mat[i][j].width, mat[i][j].height, colors[5 - mat[i][j].strength], true);
					game->AddMesh(bricks[i * 12 + j]);
				}

				if (abs(dx) > abs(dy))
					ballDir.x *= -1;
				else
					ballDir.y *= -1;
				return;
			}
		}
	}
}

void Game::bottomCollision()
{
	if (posBall.y - radius <= 0) {
		lives--;
		start = false;

		float step = widthBrick / 2;

		for (int i = 0; i < dimY; i++) {
			for (int j = 0; j < dimX; j++) {
				blocksPos[i][j] = palletPos + glm::vec3(j * step, i * step, 0);
			}
		}

		posBall = initPosBall;

		float angle = glm::radians(45.0f);
		ballDir = glm::vec3(cos(angle), sin(angle), 0);
	}
}


void Game::ballCollision()
{
	wallCollision(lastRes);

	brickCollision();

	palletCollision();

	bottomCollision();
}

void Game::resetGame(glm::ivec2 resolution)
{
	lives = 3;
	score = 0;
	start = false;

	float step = widthBrick / 2;

	for (int i = 0; i < dimY; i++) {
		for (int j = 0; j < dimX; j++) {
			blocksPos[i][j] = palletPos + glm::vec3(j * step, i * step, 0);
		}
	}

	posBall = initPosBall;

	float angle = glm::radians(45.0f);
	ballDir = glm::vec3(cos(angle), sin(angle), 0);

	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 12; j++) {
			mat[i][j].active = true;
			mat[i][j].destroying = false;
			mat[i][j].scale = 1.0f;
			mat[i][j].strength = i + 1;

			glm::vec3 color = colors[5 - mat[i][j].strength];

			std::string name = "brick" + std::to_string(i) + std::to_string(j);

			bricks[i * 12 + j] = object2D::CreateRectangle(name, mat[i][j].pos, mat[i][j].width, mat[i][j].height, color, true);

			game->AddMesh(bricks[i * 12 + j]);
		}
	}
}

void Game::initGame(glm::ivec2 resolution)
{
	left = false;
	right = false;
	start = false;
	lives = 3;
	score = 0;

	lastRes = resolution;

	float angle = glm::radians(45.0f);

	ballDir = glm::vec3(cos(angle), sin(angle), 0);

	palletPos = glm::vec3(0, 0, 0);

	generateBricks(resolution);


	glm::vec2 dim = game->CopyPallet();

	dimX = dim.x;
	dimY = dim.y;

	for (int i = 0; i < dimY; i++) {
		for (int j = 0; j < dimX; j++) {
			std::string name = "pallet" + std::to_string(i) + std::to_string(j);

			float step = widthBrick / 2;

			float posX = resolution.x / 2 - (dimX * step) / 2;
			float posY = resolution.y * 0.01f;

			palletPos = glm::vec3(posX, posY, 0);

			blocksPos[i][j] = palletPos + glm::vec3(j * step, i * step, 0);

			Mesh* block = object2D::CreateSolidBlock(name, glm::vec3(0, 0, 0), step,
				glm::vec3(0.565f, 0.569f, 0.545f), glm::vec3(1, 1, 1));
			game->AddMesh(block);

			pallet.push_back(block);
		}
	}

	radius = resolution.x * 0.01f;

	posBall = glm::vec3(resolution.x / 2, resolution.y * 0.01f + (widthBrick / 2) * dimY + radius, 0);
	initPosBall = posBall;

	ball = object2D::CreateCircle("ball", radius, glm::vec3(0, 0, 0), glm::vec3(1, 1, 1));
	game->AddMesh(ball);

	posHeart = glm::vec3(resolution.x * 0.06f, resolution.y * 0.65f + 5 * (heightBrick + 2.5f * space), 0);

	heart = object2D::CreateHeart("heart", glm::vec3(0, 0, 0), heightBrick / 4, glm::vec3(0.875f, 0.639f, 0.91f));
	
	for (Mesh* i : heart) {
		game->AddMesh(i);
	}

}

void Game::updateGame(Shader* shader, float deltaTimeSeconds)
{
	float dist = 0;

	updateBricks(shader, deltaTimeSeconds);

	for (int i = 0; i < dimY; i++) {
		for (int j = 0; j < dimX; j++) {
			modelMatrix = glm::mat3(1);
			modelMatrix *= transform2D::Translate (blocksPos[i][j].x, blocksPos[i][j].y);
			game->DrawMesh(pallet[i * dimX + j], shader, modelMatrix);
		}
	}

	for (int j = 0; j < lives; j++) {
		modelMatrix = glm::mat3(1);
		modelMatrix *= transform2D::Translate(posHeart.x + heightBrick * 1.5f * j, posHeart.y);
		for (Mesh* i : heart) {
			game->DrawMesh(i, shader, modelMatrix);
		}
	}

	startBall(deltaTimeSeconds);

	ballCollision();

	modelMatrix = glm::mat3(1);
	modelMatrix *= transform2D::Translate(posBall.x, posBall.y);
	game->DrawMesh(ball, shader, modelMatrix);

	if (start) {

		if (left) {
			dist = deltaTimeSeconds * (-speed);
		}

		if (right) {
			dist = deltaTimeSeconds * speed;
		}

		float pos1 = blocksPos[0][0].x + dist;
		float pos2 = blocksPos[0][dimX - 1].x + widthBrick / 2 + dist;

		if (pos1 > 0 && pos2 < lastRes.x) {
			for (int i = 0; i < dimY; i++) {
				for (int j = 0; j < dimX; j++) {
					blocksPos[i][j].x += dist;
				}
			}
		}
	}

	if (lives == 0) {
		resetGame(lastRes);
	}

	if (score == 60) {
		cout << "You win!\n";
		resetGame(lastRes);
	}

}
