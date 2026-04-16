//
// Created by Paweł Lipiak on 06/04/2026.
//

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
void Organizm::SetStrengh(int x) {
    strength = x;
}
