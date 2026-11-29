//
// Created by Paweł Lipiak on 16/04/2026.
//
#include <iostream>
#include "Grass.h"
Grass::Grass(World* world) {
    this->world = world;
    this->strength = 0;
    this->GenerateCoordinates(world, this);
    world->CreateOrganizm(this);
}

void Grass::Draw() const {
    std::cout<<'G';
}

void Grass::Colision(Organizm *attacker) {
    world->plansza[attacker->GetY()][attacker->GetX()] = nullptr;
    attacker->SetX(this->GetX());
    attacker->SetY(this->GetY());
    world->plansza[this->GetY()][this->GetX()] = attacker;
    this->isDead = true;
    world->logs.push_back(attacker->GetNameWhenWon() + " zjadl " + this->GetNameWhenDead());
}
