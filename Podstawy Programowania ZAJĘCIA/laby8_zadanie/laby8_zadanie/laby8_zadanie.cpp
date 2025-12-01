#include <iostream>
using namespace std;
struct person_s {
	int person_id[1000];
	ship* ship;
};
typedef struct person_s person;
struct ship_s {
	int amount_of_people;
	char* name;
};
typedef struct ship_s ship;
ship_s* CreateNewShip(char* name) {
	ship_s* ship = (ship_s*)malloc(sizeof(ship_s));
	ship->name = (char*)malloc(sizeof(char) * (strlen(name) + 1)); //+1 for '\0' 
	strcpy(ship->name, name);
	return ship;
}
void WriteAll(int n,person_s* person) {

}
int main()
{
	srand(time(NULL));
	int n;
	int number;
	char letter;
	char name[1000];
	int Q = 1;
	cin >> n;
	person_s* person = (person_s*)malloc(sizeof(person_s) * n);
	while (Q) {
		cin >> letter;
		switch (letter) {
		case 'D':
			cin >> name;
			ship* newship = CreateNewShip(name);
			break;
		case 'B':
			cin >> number;	
			break;
		case 'P':

			break;
		case 'Q':
			Q = 0;
			break;
		}
	}
}

