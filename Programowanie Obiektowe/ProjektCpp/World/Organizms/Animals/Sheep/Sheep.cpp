//
// Created by Paweł Lipiak on 19/04/2026.
//

#include "Sheep.h"
#include <iostream>
Sheep::Sheep(World *world){
    this->world = world;
    this->initiative = 4;
    this->strength = 4;
    this->GenerateCoordinates(world, this);
    world->CreateOrganizm(this);
}
Sheep::Sheep(World *world, int x, int y) {
    this->world = world;
    this->initiative = 4;
    this->strength = 4;
    this->SetX(x);
    this->SetY(y);
    world->CreateOrganizm(this);
}
void Sheep::Draw() const {
    std::cout<<'S';
}