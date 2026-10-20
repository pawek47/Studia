//
// Created by Paweł Lipiak on 21/04/2026.
//

#include "SosnowskiHogweed.h"
#include <iostream>
#include <ostream>

SosnowskiHogweed::SosnowskiHogweed(World *world) {
    this->world = world;
    this->strength = 10;
    this->GenerateCoordinates(world, this);
    world->CreateOrganizm(this);
}
SosnowskiHogweed::SosnowskiHogweed(World* world, int x, int y) {
    this->world = world;
    this->strength = 10;
    this->SetX(x);
    this->SetY(y);
    world->CreateOrganizm(this);
}
void SosnowskiHogweed::Colision(Organizm *attacker) {
        attacker->isDead = true;
        world->plansza[attacker->GetY()][attacker->GetX()] = nullptr;
        this->isDead = true;
        world->plansza[this->GetY()][this->GetX()] = nullptr;
    world->logs.push_back(attacker->GetNameWhenWon() + " zjadl " + this->GetNameWhenDead() + " przez co umiera!");
}

void SosnowskiHogweed::Action() {
    for (int i = this->GetY() - 1; i<= this->GetY() + 1; i++) {
        if (i < 1 || i > world->GetHeight()) {
            continue;
        }
        for (int j = this->GetX() - 1; j<= this->GetX() + 1; j++) {
            if (j < 1 || j > world->GetWidth()) {
                continue;
            }
            if (world->plansza[i][j] != nullptr && world->plansza[i][j]->IsHeAnimal()) {
                std::string name = world->plansza[i][j]->GetNameWhenDead();
                world->plansza[i][j]->isDead = true;
                world->plansza[i][j] = nullptr;
                world->logs.push_back(this->GetNameWhenWon() + " otrul " + name + " zabijajac go!");
            }
        }
    }
}

void SosnowskiHogweed::Draw() const {
    std::cout << 'H';
}
