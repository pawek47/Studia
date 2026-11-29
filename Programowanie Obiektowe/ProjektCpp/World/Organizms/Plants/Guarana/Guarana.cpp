//
// Created by Paweł Lipiak on 16/04/2026.
//

#include "Guarana.h"
#include <iostream>
Guarana::Guarana(World* world) {
    this->world = world;
    this->strength = 0;
    this->GenerateCoordinates(world, this);
    world->CreateOrganizm(this);
}
void Guarana::Colision(Organizm* attacker) {
    world->plansza[attacker->GetY()][attacker->GetX()] = nullptr;
    attacker->SetX(this->GetX());
    attacker->SetY(this->GetY());
    attacker->IncreaseStrengh(3);
    world->plansza[this->GetY()][this->GetX()] = attacker;
    this->isDead= true;
    world->logs.push_back(attacker->GetNameWhenWon() + " zjadl " + this->GetNameWhenDead() + " zwiekszajac swoja sile o 3!");
}
void Guarana::Draw() const {
    std::cout<<'U';
}
