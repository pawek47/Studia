#include <iostream>
#include "Milkweed.h"
#define adjustment 1
#include <cstdlib>

class Organizm;
Milkweed::Milkweed(World& world) {
    int x1=rand() % world.GetWidth() + adjustment;
    int y1=rand() % world.GetHeight() + adjustment;
    while (world.plansza[y1][x1]!=nullptr) {
        x1=rand() % world.GetWidth() + adjustment;
        x1=rand() % world.GetHeight() + adjustment;
    }
    x=x1;
    y=y1;
}
void Milkweed::Colision(Organizm* atakujacy) const {

}
void Milkweed::Draw() const {
    std::cout<<'M';
}

void Milkweed::Action() const {
    if (rand % 10 == 0) {
        Direction d = static_cast<Direction>(rand() % 4);
        int newX = x;
        int newY = y;
        switch (d) {
            case UP:   newY++; break;
            case DOWN: newY--; break;
            case LEFT: newX--; break;
            case RIGHT: newX++; break;
        }
        if (newX > 0 && newY > 0 && newX < world.GetWidth() && newY < world.GetHeight()) {
            if (world.plansza[newY][newX] == nullptr) {
                world->CreateOrganizm(new Milkweed(world));
            }
        }
    }
}
