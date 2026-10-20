//
// Created by Paweł Lipiak on 16/04/2026.
//
#include <iostream>
#include "Fox.h"
Fox::Fox(World *world) {
    this->world = world;
    this->initiative = 7;
    this->strength = 3;
    this->GenerateCoordinates(world, this);
    world->CreateOrganizm(this);
}
Fox::Fox(World *world, int x, int y) {
    this->world = world;
    this->initiative = 7;
    this->strength = 3;
    this->SetX(x);
    this->SetY(y);
    world->CreateOrganizm(this);
}
void Fox::Action() {
    age++;

    int newX = this->GetX();
    int newY = this->GetY();
    Direction d = (Direction)(rand() % 4);
    switch (d) {
        case UP:
            newY--;
            break;
        case DOWN:
            newY++;
            break;
        case LEFT:
            newX--;
            break;
        case RIGHT:
            newX++;
            break;
    }
    if (newX >= 1 && newY >= 1 && newX <= world->GetWidth() && newY <= world->GetHeight()) {
        if (world->CheckIfSomeonesHere(newY, newX)) {
            if (world->plansza[newY][newX]->GetStrengh() > this->strength ) {
                return;
            }
            else {
                world->plansza[newY][newX]->Colision(this);
            }
        }
        else {
            world->plansza[newY][newX] = this;
            world->plansza[this->GetY()][this->GetX()] = nullptr;
            this->SetX(newX);
            this->SetY(newY);
        }
    }
    else return;
}

void Fox::Draw() const {
    std::cout<<'F';
}
