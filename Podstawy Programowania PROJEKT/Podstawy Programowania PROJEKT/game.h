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
	int seed;

	HunterConfig hunters[MAX_HUNTER_TYPES];
	int hunterCount;
};
struct Star {
	float X;
	float Y;
	float speed;
};
enum Direction {
	NULL_DIR,
	LEFT,
	RIGHT,
	UP,
	DOWN,
};
struct Swallow {
	float speed;
	float X;
	float Y;
	int health = 100;
	Direction dir;
};

struct Game {
	double timer; //time in seconds
	GameConfig cfg;
	Swallow swallow;
	Star* star = new Star;
	int star_count;
};
void UpdateTick(double duration);
void InitializeGame(GameConfig &cfg);
void CreateBoard();
void HandleInput();
void gotoXY(short x, short y);

