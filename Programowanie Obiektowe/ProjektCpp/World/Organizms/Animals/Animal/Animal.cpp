//
// Created by Paweł Lipiak on 06/04/2026.
//
#define adjustment 1
#include "Animal.h"
#include <typeinfo>
Animal::Animal() {
    this->SetAge(0);
}

void Animal::Colision(Organizm *attacker) {
    if (typeid(*this) == typeid(*attacker) && this->GetAge() >= 25 && attacker->GetAge() >= 25 ) {
        int dx[] = {0, 0, -1, 1};
        int dy[] = {-1, 1, 0, 0};
        for (int i = 0; i < 4; i++) {
            int nx = this->GetX() + dx[i];
            int ny = this->GetY() + dy[i];
            if (nx >= 1 && ny >= 1 && nx <= world->GetWidth() && ny <= world->GetHeight()) {
                if (!world->CheckIfSomeonesHere(ny, nx)) {
                    Organizm* baby = this->CreateOffSpring(nx,ny);
                    world->logs.push_back(this->GetNameWhenWon() + " rozmnozyla sie!");
                    return;
                }
            }
        }
        return;
    }
    if (typeid(*this) == typeid(*attacker)) {return;}
    if (this->GetStrengh() > attacker->GetStrengh()) {
        attacker->isDead = true;
        world->plansza[attacker->GetY()][attacker->GetX()] = nullptr;
        world->logs.push_back(this->GetNameWhenWon() + " pokonala " + attacker->GetNameWhenDead());
    }
    else if (this->GetStrengh() < attacker->GetStrengh() || this->GetStrengh() == attacker->GetStrengh()) {
        world->plansza[attacker->GetY()][attacker->GetX()] = nullptr;
        attacker->SetX(this->GetX());
        attacker->SetY(this->GetY());
        world->plansza[this->GetY()][this->GetX()] = attacker;
        this->isDead = true;
        world->logs.push_back( attacker->GetNameWhenWon() + " pokonala " + this->GetNameWhenDead());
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
