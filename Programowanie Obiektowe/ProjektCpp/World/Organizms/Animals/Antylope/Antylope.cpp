//
// Created by Paweł Lipiak on 19/04/2026.
//

#include "Antylope.h"
#include <iostream>
Antylope::Antylope(World *world) {
    this->world = world;
    this->strength = 4;
    this->initiative = 4;
    this->GenerateCoordinates(world, this);
    world->CreateOrganizm(this);
}
Antylope::Antylope(World *world, int x, int y) {
    this->world = world;
    this->strength = 4;
    this->initiative = 4;
    this->SetX(x);
    this->SetY(y);
    world->CreateOrganizm(this);
}
void Antylope::Action()  {
    age++;
    int newX = this->GetX();
    int newY = this->GetY();
    Direction d = (Direction)(rand() % 4);
    switch (d) {
        case UP:
            newY -= (rand() % 2) + 1;
            break;
        case DOWN:
            newY += (rand() % 2) + 1;
            break;
        case LEFT:
            newX -= (rand() % 2) + 1;
            break;
        case RIGHT:
            newX += (rand() % 2) + 1;
            break;
    }
    if (newX >= 1 && newY >= 1 && newX <= world->GetWidth() && newY <= world->GetHeight()) {
        if (world->CheckIfSomeonesHere(newY, newX)) {
            if (world->plansza[newY][newX]->DidHeReturnAttack(this)) {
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
}
void Antylope::Draw() const {
    std::cout << 'A';
}
void Antylope::Colision(Organizm* attacker) {
    if (typeid(*this) == typeid(*attacker) && this->GetAge() >= 25 && attacker->GetAge() >= 25) {
        int dx[] = {0, 0, -1, 1};
        int dy[] = {-1, 1, 0, 0};
        for (int i = 0; i < 4; i++) {
            int nx = this->GetX() + dx[i];
            int ny = this->GetY() + dy[i];
            if (nx >= 1 && ny >= 1 && nx <= world->GetWidth() && ny <= world->GetHeight()) {
                if (!world->CheckIfSomeonesHere(ny, nx)) {
                    this->CreateOffSpring(nx, ny);
                    world->logs.push_back("Antylopa rozmnozyla sie!");
                    return;
                }
            }
        }
        return;
    }
    else if (typeid(*this) == typeid(*attacker)) return;
    if (rand() % 2 == 0) {
        if (this->GetStrengh() > attacker->GetStrengh()) {
            attacker->isDead = true;
            world->plansza[attacker->GetY()][attacker->GetX()] = nullptr;
            world->logs.push_back(this->GetNameWhenWon() + " pokonala " + attacker->GetNameWhenDead());
        }
        else {
            this->isDead = true;
            world->plansza[attacker->GetY()][attacker->GetX()] = nullptr;
            attacker->SetX(this->GetX());
            attacker->SetY(this->GetY());
            world->plansza[this->GetY()][this->GetX()] = attacker;
            world->logs.push_back(attacker->GetNameWhenWon() + " pokonala " + this->GetNameWhenDead());
        }
    }
    else {
        int newX;
        int newY;
        do {
            newX = this->GetX();
            newY = this->GetY();
            Direction d = (Direction)(rand() % 4);
            switch (d) {
                case UP:
                    newY -= (rand() % 2) + 1;
                    break;
                case DOWN:
                    newY += (rand() % 2) + 1;
                    break;
                case LEFT:
                    newX -= (rand() % 2) + 1;
                    break;
                case RIGHT:
                    newX += (rand() % 2) + 1;
                    break;
            }
        }while (world->CheckIfSomeonesHere(newY, newX)|| newX < 1 || newY < 1
         || newX > world->GetWidth()
         || newY > world->GetHeight());
        world->plansza[this->GetY()][this->GetX()] = attacker;
        world->plansza[newY][newX] = this;
        this->SetX(newX);
        this->SetY(newY);
        world->logs.push_back(this->GetNameWhenWon() + " uciekla od " + attacker->GetNameWhenDead() + "!");
    }
}