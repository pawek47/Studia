//
// Created by Paweł Lipiak on 21/04/2026.
//

#include "Human.h"
#include <iostream>
Human::Human(World* world) {
    this->world = world;
    this->strength = 5;
    this->initiative = 4;
    this->GenerateCoordinates(world, this);
    world->CreateOrganizm(this);
}
void Human::Action() {
    age++;
    if (this->DidHeMove) {
        int newX = this->GetX();
        int newY = this->GetY();
        switch (direction) {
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
                if (world->CheckIfSomeonesHere(newY, newX)) {
                    if (world->plansza[newY][newX]->DidHeReturnAttack(this)) {
                        return;
                    }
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
        this->DidHeMove = false;
    }
    if (AlzursShieldSwitch) {
        turnsSinceShield++;
        if (turnsSinceShield == 5) {
            AlzursShieldSwitch = false;
            ShouldHeHaveCooldown = true;
            turnsSinceShield = 0;
            world->logs.push_back("Tarcza Alzura wygasla");
        }
    }

    if (!AlzursShieldSwitch && ShouldHeHaveCooldown) {
        shieldCooldown++;
        if (shieldCooldown == 5) {
            shieldCooldown = 0;
            ShouldHeHaveCooldown = false;
            CanHeTurnOnAbility = true;
        }
    }
}
int Human::GetDirection() const {
    return this->direction;
}

void Human::SetDirection(int direction) {
    this->direction = (Direction)direction;
}

void Human::Colision(Organizm *attacker) {
    if (AlzursShieldSwitch) {
        world->logs.push_back(this->GetNameWhenWon() + " odstraszyl " + attacker->GetNameWhenDead() + " za pomoca Tarczy Alzura");
        int newX = attacker->GetX();
        int newY = attacker->GetY();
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
                if (world->plansza[newY][newX]->DidHeReturnAttack(attacker)) {
                    return;
                }
                world->plansza[newY][newX]->Colision(attacker);
            }
            else {
                world->plansza[newY][newX] = attacker;
                world->plansza[attacker->GetY()][attacker->GetX()] = nullptr;
                attacker->SetX(newX);
                attacker->SetY(newY);
            }
        }

    }
    else {
        if (this->GetStrengh() > attacker->GetStrengh()) {
            attacker->isDead = true;
            world->plansza[attacker->GetY()][attacker->GetX()] = nullptr;
            world->logs.push_back(this->GetNameWhenWon() + " pokonal " + attacker->GetNameWhenDead());
        }
        else if (this->GetStrengh() < attacker->GetStrengh() || this->GetStrengh() == attacker->GetStrengh()) {
            world->plansza[attacker->GetY()][attacker->GetX()] = nullptr;
            attacker->SetX(this->GetX());
            attacker->SetY(this->GetY());
            world->plansza[this->GetY()][this->GetX()] = attacker;
            this->isDead = true;
            world->logs.push_back(attacker->GetNameWhenWon() + " pokonal " + this->GetNameWhenDead());
        }
    }
}
void Human::Draw() const {
    std::cout<<'@';
}
