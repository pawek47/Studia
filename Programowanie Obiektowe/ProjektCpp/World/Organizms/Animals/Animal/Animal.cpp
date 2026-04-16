//
// Created by Paweł Lipiak on 06/04/2026.
//
#define adjustment 1
#include "Animal.h"
Animal::Animal() {
    this->SetAge(0);
}

void Animal::Colision(Organizm *attacker) {
    if (this->GetStrengh() > attacker->GetStrengh() || this->GetStrengh() == attacker->GetStrengh()) {
        attacker->isDead = true;
        world->plansza[attacker->GetY()][attacker->GetX()] = nullptr;
    }
    else if (this->GetStrengh() < attacker->GetStrengh()) {
        world->plansza[attacker->GetY()][attacker->GetX()] = nullptr;
        attacker->SetX(this->GetX());
        attacker->SetY(this->GetY());
        world->plansza[this->GetY()][this->GetX()] = attacker;
        this->isDead = true;
    }
}

void Animal::Action() {
    age++;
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
    else {
        return;
    }
}
