#include <iostream>
#include "../../../Organizms/Organizm/Organizm.h"
#include "../../Plants/Plant/Plant.h"
#include "Milkweed.h"
#define adjustment 1

class Organizm;
class Plant;
Milkweed::Milkweed(World* world)  {
    this->world = world;
    this->strength = 0;
    GenerateCoordinates(world, this);
    world->CreateOrganizm(this);
}
Milkweed::Milkweed(World* world, int x, int y) {
    this->world = world;
    this->SetAge(0);
    this->SetX(x);
    this->SetY(y);
}
void Milkweed::Colision(Organizm* attacker)  {
    world->plansza[attacker->GetY()][attacker->GetX()] = nullptr;
    attacker->SetX(this->GetX());
    attacker->SetY(this->GetY());
    world->plansza[this->GetY()][this->GetX()] = attacker;
    this->isDead= true;
    world->logs.push_back(attacker->GetNameWhenWon() + " zjadl " + this->GetNameWhenDead());
}
void Milkweed::Draw() const {
    std::cout<<'M';
}

void Milkweed::Action(){
    age++;
    bool found = false;
    if (age<5) return;
    for (int i = 0; i < 3; i++) {
        if (rand() % 20 != 0 ) continue;
        std::string s = this->GetNameWhenWon() + " rozprzestrzenil sie!";
        for (int j = 0; j < world->logs.size(); j++) {
            if (world->logs[j] == s) {
                found = true;
                break;
            }
        }
        if (!found) world->logs.push_back(s);
        Direction d = (Direction)(rand() % 4);
        int newX = x;
        int newY = y;
        switch (d) {
            case UP:   newY++; break;
            case DOWN: newY--; break;
            case LEFT: newX--; break;
            case RIGHT: newX++; break;
        }
        if (newX >= 0 + adjustment && newY >= 0 + adjustment && newX < world->GetWidth() + adjustment && newY < world->GetHeight() + adjustment) {
            if (world->plansza[newY][newX] == nullptr) {
                Milkweed* NewPlant = new Milkweed(world, newX, newY);
                world->CreateOrganizm(NewPlant);
            }
        }
    }
}
