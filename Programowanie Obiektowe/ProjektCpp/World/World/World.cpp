#include "World.h"
#include "../Organizms/Organizm/Organizm.h"
#include <iostream>
#include <vector>
#include <termios.h>
#include <unistd.h>
#define adjustment 1
using namespace std;

World::World(int szerokosc, int wysokosc) {
    width = szerokosc;
    height = wysokosc;
    int totalWidth = width + adjustment + 1;
    int totalHeight = height + adjustment + 1;
    plansza.resize(totalHeight, std::vector<Organizm*>(totalWidth, nullptr));
}
World::~World() {
    for (int i=0; i<organizms.size(); i++) {
        delete organizms[i];
    }
}
int World::getch() const{
    int ch;
    struct termios oldt, newt;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;

    newt.c_lflag &= ~(ICANON | ECHO);

    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    return ch;
}

void World::ActionOrder()  {
    std::sort(organizms.begin(), organizms.end(),
    [](Organizm* a, Organizm* b) {
        if (a->GetInitiative() == b->GetInitiative()) {
            return a->GetAge() > b->GetAge();
        }
        return a->GetInitiative() > b->GetInitiative();
    }
);
    for (int i=0; i<organizms.size(); i++) {
        if (!organizms[i]->isDead) {
            organizms[i]->Action();
        }
    }
    for (int i=0; i<organizms.size();) {
        if (organizms[i]->isDead) {
            delete organizms[i];
            organizms.erase(organizms.begin() + i);
        }
        else {
            i++;
        }
    }
}

void World::HandleInput() {
    bool rightKey = false;
    char key;
    while (!rightKey) {
        key = getch();
        switch (key) {
            case 'n':
                this->ActionOrder();
                rightKey = true;
                break;
            case 'q':
                rightKey = true;
                this->EndGame = true;
                break;
            default:
                break;
        }
    }
}
void World::DrawWorld() const {
    system("clear");
    for (int y = 0; y <= height + adjustment; y++) {
        for (int x = 0; x <= width + adjustment; x++) {
            if (y == height + adjustment || y==0) {
                cout<<"-";
            }
            else if (x == width + adjustment || x == 0) {
                cout<<"|";
            }
            else if (plansza[y][x] != nullptr) {
                plansza[y][x]->Draw();
            }
            else if (plansza[y][x] == nullptr) {
                cout<<" ";
            }
        }
        cout<<endl;
    }
}
void World::CreateOrganizm(Organizm* org) {
    organizms.push_back(org);
    plansza[org->GetY()][org->GetX()] = org;
}
bool World::CheckIfSomeonesHere(int y, int x) const {
    if (plansza[y][x] != nullptr) {
        return true;
    }
    else {
        return false;
    }
}
