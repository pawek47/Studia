#include <iostream>
using namespace std;
#define SIZE 10
enum Direction {
	Horizontal,
	Vertical,
};
void CreateBoard(char board[SIZE][SIZE]) {
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			cin >> board[j][i];
		}
	}
}
bool CheckIfNotChanged(char board[SIZE][SIZE]) {
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			if (board[j][i] == '*')
				return false;
		}
	}
	return true;
}
void SwitchToNumbers(char board[SIZE][SIZE], int row, int column, Direction direction);
void FindShip(char board[SIZE][SIZE]) {
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			if (board[j][i] == '*') {
				if (board[j + 1][i] == '*' && j+1<SIZE) {
					SwitchToNumbers(board, j, i, Horizontal);
				}
				else if (board[j][i + 1] == '*' && i+1<SIZE) {
					SwitchToNumbers(board, j, i, Vertical);
				}
				else {
					board[j][i] = '1';
				}
			}
		}
	}
}
void SwitchToNumbers(char board[SIZE][SIZE], int row, int column, Direction direction) {
	int count = 0;
	int mnoznik_horizontal = (direction == Direction::Horizontal);
	int mnoznik_vertical = (direction == Direction::Vertical);
		for (int i = 0; row + i*mnoznik_horizontal < SIZE
			&&  column+i*mnoznik_vertical < SIZE
			&& board[row + i*mnoznik_horizontal][column+i*mnoznik_vertical] == '*'; i++) {
			count++;
		}
		for (int i = 0; i < count; i++) {
			board[row + i*mnoznik_horizontal][column+i*mnoznik_vertical] = '0' + count % SIZE;
		}
}
int main() {
	char board[SIZE][SIZE];
	CreateBoard(board);
	while (!CheckIfNotChanged(board)) {
		FindShip(board);
	}
	cout << endl;
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			cout << board[j][i];
		}
		cout << endl;
	}
}