#include "World.h"
#include "../Organizms/Organizm/Organizm.h"
#include <iostream>
#include <vector>
using namespace std;

World::World(int szerokosc, int wysokosc) {
    width = szerokosc;
    height = wysokosc;
}
World::~World() {
}

void World::MakeTurn() {

}

void World::DrawWorld() const {
    system("cls");
    for (int y = 0; y <= height; y++) {
        for (int x = 0; x <= width; x++) {
            if (plansza[y][x] != nullptr) {
                plansza[y][x]->Draw();
            }
            else if (plansza[y][x] == nullptr) {
                cout<<" ";
            }
            else if (y == height || y==0) {
                cout<<"-";
            }
            else if (x == width || x == 0) {
                cout<<"|";
            }
        }
    }
}
void World::CreateOrganizm(Organizm* org) const{
    organizms.push_back(org);
}