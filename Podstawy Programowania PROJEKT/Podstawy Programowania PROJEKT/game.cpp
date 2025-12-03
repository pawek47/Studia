#include "game.h"
#include <iostream>
#include <conio.h>
#include <windows.h>
using namespace std;
Game Swallow_Game;

void InitializeGame(GameConfig& cfg) {
	Swallow_Game.cfg = cfg;
	Swallow_Game.timer = cfg.timeLimit;
	Swallow_Game.swallow.X = (Swallow_Game.cfg.mapWidth - 1) / 2;
	Swallow_Game.swallow.Y = (Swallow_Game.cfg.mapHeight - 1) / 2;
	Swallow_Game.swallow.dir = NULL_DIR;
	Swallow_Game.swallow.speed = 3.0f;
}
void gotoXY(short x, short y)
{
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD pos = { x, y }; 
	SetConsoleCursorPosition(hOut, pos);
}
void HandleInput() {
	if (Swallow_Game.swallow.dir != NULL_DIR) {
		switch (Swallow_Game.swallow.dir) {
		case UP:
			if (Swallow_Game.swallow.Y > 0) Swallow_Game.swallow.Y -= Swallow_Game.swallow.speed * 0.5f;
			break;
		case DOWN:
			if (Swallow_Game.swallow.Y < Swallow_Game.cfg.mapHeight - 2) Swallow_Game.swallow.Y += Swallow_Game.swallow.speed * 0.5f;
			break;
		case LEFT:
			if (Swallow_Game.swallow.X > 0) Swallow_Game.swallow.X -= Swallow_Game.swallow.speed * 0.5f;
			break;
		case RIGHT:
			if (Swallow_Game.swallow.X < Swallow_Game.cfg.mapWidth - 2) Swallow_Game.swallow.X += Swallow_Game.swallow.speed * 0.5f;
			break;
		}
	}
	if (_kbhit()) {
		char key = _getch();
		if (key == 'w' || key == 'W') {
			Swallow_Game.swallow.dir = UP;
		}
		if (key == 's' || key == 'S') {
			Swallow_Game.swallow.dir = DOWN;
		}
		if (key == 'a' || key == 'A') {
			Swallow_Game.swallow.dir = LEFT;
		}
		if (key == 'd' || key == 'D') {
			Swallow_Game.swallow.dir = RIGHT;
		}
		if (key == 'o' || key == 'O') if(Swallow_Game.swallow.speed > 1.0f) Swallow_Game.swallow.speed -= 1.0f;
		if (key == 'p' || key == 'P') if(Swallow_Game.swallow.speed < 5.0f)Swallow_Game.swallow.speed += 1.0f;
	}

}

void CreateBoard() {
	cout << '|';
	for (int i = 0;i < Swallow_Game.cfg.mapWidth-1; i++) {
		cout << '-';
	}
	cout << '|'<< endl;
	for (int i = 0;i < Swallow_Game.cfg.mapHeight; i++) {
		for(int j = 0; j < Swallow_Game.cfg.mapWidth; j++) {
			if (j == Swallow_Game.cfg.mapWidth - 1 || j == 0) cout << '|';
			if (i == (int)(Swallow_Game.swallow.Y) && j == (int)(Swallow_Game.swallow.X)) {
				cout << 'S';
			}
			else cout << ' ';
		} 
		cout << endl;
	}
	gotoXY(0, 0);
	for (int y = 0;y < Swallow_Game.cfg.mapHeight; y++) {
		for (int x = 0; x < Swallow_Game.cfg.mapWidth; x++) {
		}
		cout << endl;
	}
	for (int i = 0;i < Swallow_Game.cfg.mapWidth; i++) cout << '-';

	if((int)Swallow_Game.timer % 60>=10 && Swallow_Game.timer >= 60) cout  << endl << "time left: " << (int)Swallow_Game.timer/60 << ":" << (int)Swallow_Game.timer % 60 << endl;
	else if ((int)Swallow_Game.timer % 60 < 10 && Swallow_Game.timer >= 60) cout << endl << "time left: " << (int)Swallow_Game.timer / 60 << ":0" << ((int)Swallow_Game.timer % 60)%10 << endl;
	else if((int)Swallow_Game.timer < 60)cout << endl << "time left: " << (int)Swallow_Game.timer << " seconds" << endl;
	if (Swallow_Game.timer == 0) {
	}
	cout << "current swallow speed: " << (int)Swallow_Game.swallow.speed << endl;
}

void UpdateTick(double duration) {
	Swallow_Game.timer-= duration;
	CreateBoard();
	HandleInput();
	
}