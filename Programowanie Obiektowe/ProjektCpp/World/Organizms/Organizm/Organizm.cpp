//
// Created by Paweł Lipiak on 06/04/2026.
//
#define adjustment 1
#include "Organizm.h"
int Organizm::GetInitiative() const {
    return initiative;
}
int Organizm::GetX() const {
    return x;
}
int Organizm::GetY() const {
    return y;
}
void Organizm::SetX(int i) {
    x = i;
}
void Organizm::SetY(int i) {
    y = i;
}
int Organizm::GetStrengh() const {
    return strength;
}
void Organizm::IncreaseStrengh(int x) {
    strength += x;
}
void Organizm::GenerateCoordinates(World* world, Organizm* org) {
    int x1,y1;
    do {
        x1 = rand() % world->GetWidth() + adjustment;
        y1 = rand() % world->GetHeight() + adjustment;
    }while (world->plansza[y1][x1] != nullptr);
    org->SetX(x1);
    org->SetY(y1);
}
int Organizm::GetAge() const{
    return age;
}
void Organizm::SetAge(int new_age) {
    age = new_age;
}