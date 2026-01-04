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
enum Border {
    UPPER,
    LOWER,
    b_LEFT,
    b_RIGHT
};
struct Hunter {
    float X;
    float Y;
    float dirX;
    float dirY;
    int remaining_bounces;
    HunterConfig* cfg;
    Border border;
    bool setToRespawn;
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
    int max_stars;
    int max_hunters;

    HunterConfig hunters[MAX_HUNTER_TYPES];
    int hunterCfgCount;
};
struct Star {
    float X;
    float Y = -1;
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
    float health = 100;
    int star_count = 0;
    Direction dir;
};

struct Game {
    double timer; //time in seconds
    GameConfig cfg;
    Swallow swallow;
    Star* stars;
    int current_stars_amount = 0;
    Hunter* hunters;
    int current_hunters_amount = 0;
    int level = 1;
    int dynamic_hunter_limit = 2;
};
int UpdateTick(double duration);
void InitializeGame(GameConfig& cfg);
void CreateBoard();
void HandleInput();
void gotoXY(short x, short y);
void ShowConsoleCursor(bool showFlag);
void EndGame();
void UpdateStarsPosition(float duration);
bool DrawStars(int x, int y);
bool CheckIfStarExist(int index);