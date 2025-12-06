#include "game.h"
#include <iostream>
#include <conio.h>
#include <windows.h>
using namespace std;
Game Swallow_Game;

void ShowConsoleCursor(bool showFlag)
{
	HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);

	CONSOLE_CURSOR_INFO     cursorInfo;

	GetConsoleCursorInfo(out, &cursorInfo);
	cursorInfo.bVisible = showFlag; // set the cursor visibility
	SetConsoleCursorInfo(out, &cursorInfo);
}


void InitializeGame(GameConfig& cfg) {
	Swallow_Game.cfg = cfg;
	Swallow_Game.timer = cfg.timeLimit;
	Swallow_Game.swallow.X = (Swallow_Game.cfg.mapWidth - 1) / 2;
	Swallow_Game.swallow.Y = (Swallow_Game.cfg.mapHeight - 1) / 2;
	Swallow_Game.swallow.dir = NULL_DIR;
	Swallow_Game.swallow.speed = 3.0f;
	Swallow_Game.hunters = (Hunter*)malloc(sizeof(Hunter) * cfg.max_hunters);
	Swallow_Game.stars = (Star*)malloc(sizeof(Star)*cfg.max_stars);

	for (int i = 0; i < cfg.max_stars; i++) {
		Swallow_Game.stars[i].Y = -1;
	}
	for (int i = 0; i < cfg.max_hunters; i++) {
		Swallow_Game.hunters[i].Y = -1;
		Swallow_Game.hunters[i].X = -1;
	}
	ShowConsoleCursor(false);
}

void gotoXY(short x, short y)
{
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD pos = { x, y }; 
	SetConsoleCursorPosition(hOut, pos);
}
void CreateHunter() {
	if (Swallow_Game.current_hunters_amount >= Swallow_Game.cfg.max_hunters)
		return;
	for (int i = 0; i < Swallow_Game.cfg.max_hunters; i++) {
		if (Swallow_Game.hunters[i].Y == -1 && Swallow_Game.hunters[i].X == -1) {
			 Swallow_Game.hunters[i].cfg = &Swallow_Game.cfg.hunters[rand() % Swallow_Game.cfg.hunterCfgCount];

		}
	}
}
void CheckCollisionsWithStars() {
for (int i = 0; i < Swallow_Game.cfg.max_stars; i++) {
		if ((int)Swallow_Game.stars[i].X == (int)Swallow_Game.swallow.X && (int)Swallow_Game.stars[i].Y == (int)Swallow_Game.swallow.Y) {
			Swallow_Game.stars[i].Y = -1;
			Swallow_Game.swallow.star_count++;
		}
	}
}

bool CheckIfStarExist(int index) {
	if (Swallow_Game.stars[index].Y == -1) {
		return true;
	}
	return false;
}

bool DrawStars(int x, int y) {
	for (int i = 0; i < Swallow_Game.cfg.max_stars; i++) {
		if (x == (int)Swallow_Game.stars[i].X && y == (int)Swallow_Game.stars[i].Y)
			return true;
	}
	return false;
	
}

void UpdateStarsPosition(float duration) {
	for (int i = 0; i < Swallow_Game.cfg.max_stars; i++) {
		if (Swallow_Game.stars[i].Y > Swallow_Game.cfg.mapHeight) {
			Swallow_Game.current_stars_amount--;
			Swallow_Game.stars[i].Y = -1;
		}
		else if (Swallow_Game.stars[i].Y < Swallow_Game.cfg.mapHeight) {
			Swallow_Game.stars[i].Y += duration * Swallow_Game.stars[i].speed;
		}
	}
}

void CreateStars(int duration) {
	int lating_stars = (rand() % 10) +1;
	if (Swallow_Game.current_stars_amount >= Swallow_Game.cfg.max_stars)
		return;
	if (lating_stars > 0 && lating_stars < 20) {
		for (int i = 0; i < Swallow_Game.cfg.max_stars; i++) {
			if ((int)Swallow_Game.stars[i].Y < 0) {
				Swallow_Game.stars[i].Y = 1;
				Swallow_Game.stars[i].speed = (rand() % 3) + 3;
				Swallow_Game.stars[i].X = (rand() % Swallow_Game.cfg.mapWidth) + 1;
				Swallow_Game.current_stars_amount++;
			}
		}
	}
}
bool DrawSwallow(int x, int y) {
	if (x == (int)Swallow_Game.swallow.X && y == (int)Swallow_Game.swallow.Y) {
		return true;
	}
	return false;
}

void EndGame() {
	free(Swallow_Game.stars);
	free(Swallow_Game.hunters);
}
void UpdateSwallowPosition() {

	if (Swallow_Game.swallow.dir == NULL_DIR)
		return;

	float adjustment = Swallow_Game.swallow.speed * 0.5f;
	switch (Swallow_Game.swallow.dir) {
	case UP:
		Swallow_Game.swallow.Y -= adjustment;
		if (Swallow_Game.swallow.Y < 1) Swallow_Game.swallow.Y = 1;
		break;
	case DOWN:
		Swallow_Game.swallow.Y += adjustment;
		if (Swallow_Game.swallow.Y > Swallow_Game.cfg.mapHeight) Swallow_Game.swallow.Y = Swallow_Game.cfg.mapHeight;
		break;
	case LEFT:
		Swallow_Game.swallow.X -= adjustment;
		if (Swallow_Game.swallow.X < 1) Swallow_Game.swallow.X = 1;
		break;
	case RIGHT:
		Swallow_Game.swallow.X += adjustment;
		if (Swallow_Game.swallow.X > Swallow_Game.cfg.mapWidth) Swallow_Game.swallow.X = Swallow_Game.cfg.mapWidth;
		break;
	}
	
}

void HandleInput() {
	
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
	for (int i = 0;i < Swallow_Game.cfg.mapWidth; i++) {
		cout << '-';
	}
	cout << '|'<< endl;

	for (int i = 1; i <= Swallow_Game.cfg.mapHeight; i++) {
		cout << '|';
		for(int j = 1; j <= Swallow_Game.cfg.mapWidth; j++) {
			if (DrawSwallow(j, i))
				cout << 'S';
			else if (DrawStars(j,i)) {
				cout << '*';
			}
			else
				cout << ' ';
		}
		cout << '|';
		cout << endl;
	}
	for (int i = 0;i <= Swallow_Game.cfg.mapWidth+1; i++) cout << '-';
	if((int)Swallow_Game.timer % 60>=10 && Swallow_Game.timer >= 60) cout  << endl << "time left: " << (int)Swallow_Game.timer/60 << ":" << (int)Swallow_Game.timer % 60 << endl;
	else if ((int)Swallow_Game.timer % 60 < 10 && Swallow_Game.timer >= 60) cout << endl << "time left: " << (int)Swallow_Game.timer / 60 << ":0" << ((int)Swallow_Game.timer % 60)%10 << endl;
	else if((int)Swallow_Game.timer < 60)cout << endl << "time left: " << (int)Swallow_Game.timer << " seconds" << "   " << endl;
	if (Swallow_Game.timer == 0) {
	}
	cout << "current swallow speed: " << (int)Swallow_Game.swallow.speed << endl;
	cout << "stars collected: " << Swallow_Game.swallow.star_count << "/" << Swallow_Game.cfg.starQuota << endl;
	cout << "swallow hp: " << Swallow_Game.swallow.health;
	
}

int UpdateTick(double duration) {
	Swallow_Game.timer-= duration;
	HandleInput();
	CreateStars(duration);
	CheckCollisionsWithStars();
	UpdateStarsPosition(duration);
	UpdateSwallowPosition();
	if (Swallow_Game.timer < 0 || Swallow_Game.swallow.star_count == Swallow_Game.cfg.starQuota) {
		if (Swallow_Game.timer < 0) {
			system("cls");
			cout << "You lost! Time is up!" << endl;
			cout << "You collected " << Swallow_Game.swallow.star_count << " stars!" << endl;
			return 0;
		}
		else if (Swallow_Game.swallow.star_count == Swallow_Game.cfg.starQuota) {
			system("cls");
			cout << "You won! You collected " << Swallow_Game.cfg.starQuota << " stars!" << endl;
			return 0;
		}
	}

	CreateBoard();
	return 1;
}