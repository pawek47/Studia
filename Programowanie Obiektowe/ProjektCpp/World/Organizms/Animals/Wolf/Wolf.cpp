//
// Created by Paweł Lipiak on 16/04/2026.
//
#include "Wolf.h"
#include <iostream>
#include "../../../Organizms/Organizm/Organizm.h"
Wolf::Wolf(World* world) {
    this->world = world;
    this->GenerateCoordinates(world, this);
    this->strength = 9;
    this->initiative = 5;
    world->CreateOrganizm(this);
}
Wolf::Wolf(World* world, int x, int y) {
    this->world = world;
    this->strength = 9;
    this->initiative = 5;
    this->SetX(x);
    this->SetY(y);
    world->CreateOrganizm(this);
}
void Wolf::Draw() const {
    std::cout<<'W';
}
bool Wolf::DidHeReturnAttack(Organizm* attacker) const {
    return false;
}