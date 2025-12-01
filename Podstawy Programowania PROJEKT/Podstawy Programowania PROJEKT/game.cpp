#include "game.h"
#include <iostream>
using namespace std;
Game Swallow_Game;
void InitializeGame(GameConfig& cfg) {
	Swallow_Game.cfg = cfg;
	Swallow_Game.timer = cfg.timeLimit;
	cout << "Game initialized with map size " << cfg.mapWidth << "x" << cfg.mapHeight << " and time limit " << cfg.timeLimit << " seconds." << endl;
}
void CreateBoard() {
	for (int i = 0;i < Swallow_Game.cfg.mapWidth;i++) {
		for (int j = 0;j < Swallow_Game.cfg.mapHeight;j++) {
			cout << "#";
		}
	}
	cout << (int)Swallow_Game.timer << endl;
}

void PlayGame(double duration) {
	Swallow_Game.timer-= duration;
	CreateBoard();
	
}