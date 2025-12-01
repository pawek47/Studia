#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdlib>
#include <cstring>
using namespace std;

struct Statek {
    char nazwa[26];
    int liczba_osob_w_zalodze;
    int liczba_referencji;
};
struct Osoba {
    int numer;
    Statek* statek;
};
Statek* create_ship(char* name) {
    Statek* nowy = (Statek*)malloc(sizeof(Statek));
    if (nowy == NULL) return NULL;
    strcpy(nowy->nazwa, name);
    nowy->liczba_osob_w_zalodze = 0;
    nowy->liczba_referencji = 0;
    return nowy;
}

void AssignPersonToShip(Osoba* person, Statek* ship) {
    if (person->statek != NULL) {
        person->statek->liczba_osob_w_zalodze--;
    }
    person->statek = ship;
    ship->liczba_osob_w_zalodze++;
}

int PrintShipInfo(Osoba* person) {
    if (person->statek == NULL) {
        cout << "Person " << person->numer << ": -" << endl;
        return 0;
    }
    cout << "Person " << person->numer << ": " << person->statek->nazwa << ", crew: " << person->statek->liczba_osob_w_zalodze << endl;
    return 0;
}

int main()
{
    char name[26];
    int person_number;
    int Q = 1;
    int n;
    char letter;
    Statek* current_ship = NULL;

    cin >> n;
    Osoba* people_array = (Osoba*)malloc(n * sizeof(Osoba));

    for (int i = 0; i < n; i++) {
        cin >> people_array[i].numer;
        people_array[i].statek = NULL;
    }
    while (Q) {
        cin >> letter;
        switch (letter) {
        case 'D':
            cin >> name;
            if (current_ship != NULL) {
                if (current_ship->liczba_osob_w_zalodze == 0)
                    free(current_ship);
            }
            current_ship = create_ship(name);
            break;
        case 'B':
            cin >> person_number;
            {
                int found_index = -1;
                for (int i = 0; i < n; i++) {
                    if (people_array[i].numer == person_number) {
                        found_index = i;
                        break;
                    }
                }
                if (found_index == -1) {
                    cout << "Wrong Id" << endl;
                    break;
                }

                if (current_ship != NULL) {
                    AssignPersonToShip(&people_array[found_index], current_ship);
                }
            }
            break;

        case 'P':
            cout << "Log: " << endl; 
            for (int i = 0; i < n; i++) {
                PrintShipInfo(&people_array[i]);
            }
            break;
        case 'Q':
            if (current_ship != NULL && current_ship->liczba_osob_w_zalodze == 0) {
                free(current_ship);
            }
            free(people_array);
            Q = 0;
            break;
        }
    }
    return 0;
}