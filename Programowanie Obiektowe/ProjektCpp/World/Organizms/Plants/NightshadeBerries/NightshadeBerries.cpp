//
// Created by Paweł Lipiak on 06/04/2026.
//
#include <iostream>
#include "NightshadeBerries.h"
class Organizm;
class Plant;
NightshadeBerries::NightshadeBerries(World* world)  {
    this->world = world;
    this->strength = 99;
    this->GenerateCoordinates(world,this);
    world->CreateOrganizm(this);
}

void NightshadeBerries::Draw() const {
    std::cout<<'B';
}
void NightshadeBerries::Colision(Organizm* attacker) {
    attacker->isDead = true;
    this->isDead = true;
    world->plansza[this->GetY()][this->GetX()] = nullptr;
    world->plansza[attacker->GetY()][attacker->GetX()] = nullptr;
    world->logs.push_back(attacker->GetNameWhenWon() + " zjadl " + this->GetNameWhenDead() + " przez co umiera!");
}
