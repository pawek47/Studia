//
// Created by Paweł Lipiak on 16/04/2026.
//
#include <iostream>
#include "Turtle.h"
#define adjustment 1
Turtle::Turtle(World* world) {
    this->world = world;
    this->GenerateCoordinates(world, this);
    this->strength = 2;
    this->initiative = 1;
    world->CreateOrganizm(this);
}
Turtle::Turtle(World* world, int x, int y) {
    this->world = world;
    this->strength = 2;
    this->initiative = 1;
    this->SetX(x);
    this->SetY(y);
    world->CreateOrganizm(this);
}
void Turtle::Action() {
    age++;
    if (rand() % 4 == 0) {
        int newX=this->GetX();
        int newY=this->GetY();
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
                if (world->plansza[newY][newX]->DidHeReturnAttack(this)) {
                    return;
                }
                world->plansza[newY][newX]->Colision(this);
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
}

bool Turtle::DidHeReturnAttack(Organizm* attacker) const {
    if (attacker->GetStrengh() < 5) {
        return true;
    }
    else {
        return false;
    }
}
void Turtle::Draw() const {
    std::cout<<'T';
}