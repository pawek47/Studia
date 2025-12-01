#pragma once
#include <iostream>
#define MAX_HUNTER_TYPES 5
struct HunterConfig
{
	int type;
	int shapeWidth;
	int shapeHeight;
	int speed;
	int bounces;
	int damage;
};

struct GameConfig
{
	int mapWidth;
	int mapHeight;
	int starQuota;
	int timeLimit; //time in seconds
	int starSpawnInterval;
	int hunterSpawnInterval;

	HunterConfig hunters[MAX_HUNTER_TYPES];
	int hunterCount;
};
struct Star {
	float X;
	float Y;
	float speed;
};
struct Game {
	double timer; //time in seconds
	GameConfig cfg;
};
struct Swallow {
	float speed;
	float X;
	float Y;
	int health = 100;
	enum Direction {
		LEFT,
		RIGHT,
		UP,
		DOWN
	};
};
void PlayGame(double duration);
void InitializeGame(GameConfig &cfg);
void CreateBoard();

