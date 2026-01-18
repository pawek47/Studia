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

void SetColor(int color) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hConsole, color);
	// 7 = White (domyœlny), 10 = Green (Jaskó³ka), 
	// 12 = Red (Hunter), 14 = Yellow (Gwiazda), 11 = Cyan (Status)
}

void InitializeGame(GameConfig& cfg) {
	system("mode con: cols=100 lines=40");
	Swallow_Game.cfg = cfg;
	Swallow_Game.timer = cfg.timeLimit;
	Swallow_Game.swallow.X = (Swallow_Game.cfg.mapWidth - 1) / 2;
	Swallow_Game.swallow.Y = (Swallow_Game.cfg.mapHeight - 1) / 2;
	Swallow_Game.swallow.dir = NULL_DIR;
	Swallow_Game.swallow.speed = 3.0f;
<<<<<<< HEAD
	Swallow_Game.hunters = (Hunter*)malloc(sizeof(Hunter) * cfg.max_hunters);
	Swallow_Game.stars = (Star*)malloc(sizeof(Star)*cfg.max_stars);

	for (int i = 0; i < cfg.max_stars; i++) {
		Swallow_Game.stars[i].Y = -1;
	}
	for (int i = 0; i < cfg.max_hunters; i++) {
		Swallow_Game.hunters[i].Y = -1;
		Swallow_Game.hunters[i].X = -1;
		Swallow_Game.hunters[i].setToRespawn = true;
		Swallow_Game.hunters[i].cfg = nullptr;
	}
	ShowConsoleCursor(false);
}

void CollisionsWithHunters() {

	for (int i = 0; i < Swallow_Game.cfg.max_hunters; i++) {
		if (Swallow_Game.hunters[i].setToRespawn || Swallow_Game.hunters[i].cfg == nullptr)
			continue;
		if (Swallow_Game.swallow.X >= Swallow_Game.hunters[i].X && Swallow_Game.swallow.X <= Swallow_Game.hunters[i].X + Swallow_Game.hunters[i].cfg->shapeWidth &&
			Swallow_Game.swallow.Y >= Swallow_Game.hunters[i].Y && Swallow_Game.swallow.Y <= Swallow_Game.hunters[i].Y + Swallow_Game.hunters[i].cfg->shapeHeight) {
			Swallow_Game.swallow.health -= Swallow_Game.hunters[i].cfg->damage;
			Swallow_Game.hunters[i].setToRespawn = true;
			Swallow_Game.current_hunters_amount--;
		}
	}
=======
	Swallow_Game.star->Y = 1;
>>>>>>> d392ead0373cb6de9501d02e887100af6c32866d
}
void gotoXY(short x, short y)
{
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD pos = { x, y }; 
	SetConsoleCursorPosition(hOut, pos);
}
<<<<<<< HEAD

// tangens - y, ctg - x
void UpdateHunterPosition(float deltaTime) {
	for (int i = 0; i < Swallow_Game.cfg.max_hunters; i++) {
		Swallow_Game.hunters[i].X += Swallow_Game.hunters[i].dirX * deltaTime * Swallow_Game.cfg.hunters->speed * 5.0f;
		Swallow_Game.hunters[i].Y += Swallow_Game.hunters[i].dirY * deltaTime * Swallow_Game.cfg.hunters->speed * 5.0f;

		bool bounced = false;
		if (Swallow_Game.hunters[i].X <= 1) { //odbicie boczne lewe
			bounced = true;
			Swallow_Game.hunters[i].dirX *= -1;
		}
		else if (Swallow_Game.hunters[i].X >= Swallow_Game.cfg.mapWidth) { //odbicie boczne prawe
			bounced = true;
			Swallow_Game.hunters[i].dirX *= -1;
		}
		else if (Swallow_Game.hunters[i].Y <= 1) { //odbicie gorne
			bounced = true;
			Swallow_Game.hunters[i].dirY *= -1;
		}
		else if (Swallow_Game.hunters[i].Y >= Swallow_Game.cfg.mapHeight) { //odbicie dolne
			bounced = true;
			Swallow_Game.hunters[i].dirY *= -1;
		}
		if (bounced) {
			Swallow_Game.hunters[i].remaining_bounces--;
			if (Swallow_Game.hunters[i].remaining_bounces == 0) {
				Swallow_Game.hunters[i].setToRespawn = true;
				Swallow_Game.current_hunters_amount--;
			}
=======
void CreateStars() {
 	Swallow_Game.star->X = rand() % ((int)(Swallow_Game.cfg.mapWidth - 2)) + 1;
	Swallow_Game.star->speed = (rand() % 3 + 1) * 0.5f;
	if(Swallow_Game.star->Y < Swallow_Game.cfg.mapHeight) Swallow_Game.star->Y+=Swallow_Game.star->speed*0.5f;
}

void DrawStars() {
	gotoXY(1, 1);
	CreateStars();
	for (int i = 1; i < Swallow_Game.cfg.mapHeight-1; i++) {
		for(int j=1; j< Swallow_Game.cfg.mapWidth-1; j++) {
			if (j == (int)(Swallow_Game.star->X) && i == (int)(Swallow_Game.star->Y)) {
				cout << '*';
			}
			else cout << ' ';
		}
		cout << endl;
	}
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
>>>>>>> d392ead0373cb6de9501d02e887100af6c32866d
		}
		if ((int)Swallow_Game.swallow.X <= 0) {
			Swallow_Game.swallow.X = 0;
		}
		if ((int)Swallow_Game.swallow.X >= Swallow_Game.cfg.mapWidth - 1) {
			Swallow_Game.swallow.X = Swallow_Game.cfg.mapWidth - 2;
		}
		if((int)Swallow_Game.swallow.Y <= 0) {
			Swallow_Game.swallow.Y = 0;
		}
		if ((int)Swallow_Game.swallow.Y >= Swallow_Game.cfg.mapHeight - 1) {
			Swallow_Game.swallow.Y = Swallow_Game.cfg.mapHeight - 2;
		}
	}

}
void CreateHunter() {
	int elapsed_time = (int)(Swallow_Game.cfg.timeLimit - Swallow_Game.timer);
	if (elapsed_time > (Swallow_Game.timer / 3) && elapsed_time < (2*Swallow_Game.timer/3)) {
		Swallow_Game.dynamic_hunter_limit++;
	}

	if (Swallow_Game.dynamic_hunter_limit > Swallow_Game.cfg.max_hunters)
		Swallow_Game.dynamic_hunter_limit = Swallow_Game.cfg.max_hunters;

	if (Swallow_Game.current_hunters_amount >= Swallow_Game.dynamic_hunter_limit)
		return;

	int bonus_bounces = elapsed_time / 45;

	for (int i = 0; i < Swallow_Game.cfg.max_hunters; i++) {
		if (Swallow_Game.hunters[i].setToRespawn && Swallow_Game.current_hunters_amount < Swallow_Game.dynamic_hunter_limit) {

			Swallow_Game.hunters[i].cfg = &Swallow_Game.cfg.hunters[rand() % Swallow_Game.cfg.hunterCfgCount];
			Swallow_Game.hunters[i].border = (Border)(rand() % 4);

			switch (Swallow_Game.hunters[i].border) {
			case UPPER:
				Swallow_Game.hunters[i].Y = 1;
				Swallow_Game.hunters[i].X = (rand() % (Swallow_Game.cfg.mapWidth - Swallow_Game.hunters[i].cfg->shapeWidth)) + Swallow_Game.hunters[i].cfg->shapeWidth;
				break;
			case LOWER:
				Swallow_Game.hunters[i].Y = Swallow_Game.cfg.mapHeight;
				Swallow_Game.hunters[i].X = (rand() % (Swallow_Game.cfg.mapWidth - Swallow_Game.hunters[i].cfg->shapeWidth)) + Swallow_Game.hunters[i].cfg->shapeWidth;
				break;
			case b_LEFT:
				Swallow_Game.hunters[i].Y = (rand() % (Swallow_Game.cfg.mapHeight - Swallow_Game.hunters[i].cfg->shapeHeight)) + Swallow_Game.hunters[i].cfg->shapeHeight;
				Swallow_Game.hunters[i].X = 1;
				break;
			case b_RIGHT:
				Swallow_Game.hunters[i].Y = (rand() % (Swallow_Game.cfg.mapHeight - Swallow_Game.hunters[i].cfg->shapeHeight)) + Swallow_Game.hunters[i].cfg->shapeHeight;
				Swallow_Game.hunters[i].X = Swallow_Game.cfg.mapWidth;
				break;
			}

			float dx = Swallow_Game.swallow.X - Swallow_Game.hunters[i].X;
			float dy = Swallow_Game.swallow.Y - Swallow_Game.hunters[i].Y;
			float length = sqrt(dx * dx + dy * dy);
			if (length != 0) {
				Swallow_Game.hunters[i].dirX = dx / length;
				Swallow_Game.hunters[i].dirY = dy / length;
			}
			else {
				Swallow_Game.hunters[i].dirX = 0;
				Swallow_Game.hunters[i].dirY = 0;
			}

			Swallow_Game.hunters[i].remaining_bounces = Swallow_Game.hunters[i].cfg->bounces + bonus_bounces;

			Swallow_Game.hunters[i].setToRespawn = false;
			Swallow_Game.current_hunters_amount++;
		}
	}
}
bool DrawHunter(int x, int y) {
	for (int i = 0; i < Swallow_Game.cfg.max_hunters; i++) {
		if (Swallow_Game.hunters[i].setToRespawn) continue;
		if (x >= Swallow_Game.hunters[i].X && x <= Swallow_Game.hunters[i].X + Swallow_Game.hunters[i].cfg->shapeWidth &&
			y >= Swallow_Game.hunters[i].Y && y <= Swallow_Game.hunters[i].Y + Swallow_Game.hunters[i].cfg->shapeHeight) {
			return true;
		}
	}
	return false;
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
	SetColor(7);
	cout << '|';
	for (int i = 0;i < Swallow_Game.cfg.mapWidth; i++) {
		cout << '-';
	}
<<<<<<< HEAD
	cout << '|';
	SetColor(11);
	cout << "  Player: Swallow_01 | Level: " << Swallow_Game.level << endl;
	SetColor(7);

	for (int i = 1; i <= Swallow_Game.cfg.mapHeight; i++) {
		cout << '|';
		for(int j = 1; j <= Swallow_Game.cfg.mapWidth; j++) {
			if (DrawSwallow(j, i)) {
				if (Swallow_Game.swallow.health > 50) SetColor(10);
				else SetColor(12);
=======
	cout << '|'<< endl;
	for (int i = 0;i < Swallow_Game.cfg.mapHeight; i++) {
		for(int j = 0; j < Swallow_Game.cfg.mapWidth; j++) {
			if (j == Swallow_Game.cfg.mapWidth - 1 || j == 0) cout << '|';
			if (i == (int)(Swallow_Game.swallow.Y ) && j == (int)(Swallow_Game.swallow.X)) {
>>>>>>> d392ead0373cb6de9501d02e887100af6c32866d
				cout << 'S';
			}
			else if (DrawStars(j,i)) {
				SetColor(14);
				cout << '*';
			}
			else if (DrawHunter(j, i)) {
				SetColor(12); 

				bool found = false;
				for (int k = 0; k < Swallow_Game.cfg.max_hunters; k++) {
					if (Swallow_Game.hunters[k].setToRespawn) continue;

					if (j >= Swallow_Game.hunters[k].X &&
						j < Swallow_Game.hunters[k].X + Swallow_Game.hunters[k].cfg->shapeWidth &&
						i >= Swallow_Game.hunters[k].Y &&
						i < Swallow_Game.hunters[k].Y + Swallow_Game.hunters[k].cfg->shapeHeight)
					{
						if (Swallow_Game.hunters[k].remaining_bounces > 9)
							cout << '#';
						else
							cout << Swallow_Game.hunters[k].remaining_bounces;

						found = true;
						break; 
					}
				}
				if (!found) cout << '#';
			}
			else
				cout << ' ';
		}
		SetColor(7);
		cout << '|';
		cout << endl;
	}
	for (int i = 0;i <= Swallow_Game.cfg.mapWidth+1; i++) cout << '-';
	SetColor(11);
	if((int)Swallow_Game.timer % 60>=10 && Swallow_Game.timer >= 60) cout  << endl << "time left: " << (int)Swallow_Game.timer/60 << ":" << (int)Swallow_Game.timer % 60 << endl;
	else if ((int)Swallow_Game.timer % 60 < 10 && Swallow_Game.timer >= 60) cout << endl << "time left: " << (int)Swallow_Game.timer / 60 << ":0" << ((int)Swallow_Game.timer % 60)%10 << endl;
	else if((int)Swallow_Game.timer < 60)cout << endl << "time left: " << (int)Swallow_Game.timer << " seconds" << "   " << endl;
	if (Swallow_Game.timer == 0) {
	}
	cout << "current swallow speed: " << (int)Swallow_Game.swallow.speed << endl;
	cout << "stars collected: " << Swallow_Game.swallow.star_count << "/" << Swallow_Game.cfg.starQuota << endl;
	cout << "swallow hp: " << Swallow_Game.swallow.health << " ";
	
}

int UpdateTick(double duration) {
	Swallow_Game.timer -= duration;
	HandleInput();
	CreateStars(duration);
	CreateHunter();
	CheckCollisionsWithStars();
	CollisionsWithHunters();
	UpdateStarsPosition(duration);
	UpdateSwallowPosition();
	UpdateHunterPosition(duration);
	if (Swallow_Game.timer < 0 || Swallow_Game.swallow.star_count == Swallow_Game.cfg.starQuota || Swallow_Game.swallow.health <= 0) {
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
		else if (Swallow_Game.swallow.health <= 0) {
			system("cls");
			cout << "You Lost! You got hunted!" << endl;
			cout << "You collected " << Swallow_Game.swallow.star_count << " stars!" << endl;
			return 0;
		}
	}

	CreateBoard();
	return 1;
}