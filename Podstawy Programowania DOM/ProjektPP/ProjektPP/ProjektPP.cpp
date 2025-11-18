#include <iostream>
#include <conio.h>
#include "Swallow.cpp"
using namespace std;
#pragma warning(disable : 4996)
#define SIZE 25
void CreateBoard() {
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			if (j == SIZE - 1 && i!=SIZE-1) {
				cout << "||";
			}
			else if (i == SIZE - 1 && j != SIZE - 1) {
				cout << "_";
			}
			else if (i == SIZE - 1 && j == SIZE - 1)
				cout << "//";
			else if(j!=SIZE-1 && i!=SIZE-1) cout << " ";
			
			
		}
		cout << endl;
	}
}
struct { //hunter
	int health = 100;

}	Hunter;
int move() {
	return 0;
}
void play(int* game) {
	char c = getch();
	switch (c) {
	case 'w':
		move();
		break;
	case 's':
		break;
	case 'd':
		break;
	case 'a':
		break;
	}

}
int main()
{
	CreateBoard();
	int game = 1;
	Swallow swallow;
	while (game) {
		play(&game);
	}
	return 0;
}

