#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "core/gpu/shader.h"

#include "utils/glm_utils.h"


namespace m1 {
	class Tema1;
}

struct Brick {
	glm::vec3 pos;
	int strength;
	bool active;
	float width;
	float height;
	bool destroying = false;
	float scale = 1.0f;
};

class Game {
public:
		Game(m1::Tema1* game) : game(game) {};

		void initGame(glm::ivec2 resoltuion);
		void updateGame(Shader* shader, float deltaTimeSeconds);
		void generateBricks(glm::ivec2 resolution);
		void updateBricks(Shader* shader, float deltaTimeSeconds);
		void keyPress(int key);
		void keyRelease(int key);
		void startBall(float deltaTimeSeconds);
		void ballCollision();
		void brickCollision();
		void wallCollision(glm::ivec2 resolution);
		void palletCollision();
		void bottomCollision();
		void resetGame(glm::ivec2 resolution);
		int getScore();
		bool getShake();
		void setShake(bool shake);

private:
	m1::Tema1* game;

	Brick mat[5][12];
	glm::mat3 modelMatrix;
	float space;
	float widthBrick;
	float heightBrick;

	std::vector<Mesh*> bricks;
	std::vector<Mesh*> pallet;
	Mesh* ball;
	std::vector<Mesh*> heart;

	bool left;
	bool right;
	float speed = 400;
	glm::vec3 palletPos;
	glm::vec3 posBall;
	glm::vec3 initPosBall;
	float radius;
	glm::vec3 blocksPos[10][10];
	int dimX, dimY;
	glm::vec3 posHeart;
	bool start;
	int lives;
	int score;
	float ballSpeed = 300;
	glm::vec3 ballDir;
	bool shake = false;
	glm::ivec2 lastRes;
};
