//
// Created by Paweł Lipiak on 06/04/2026.
//

#include "Organizm.h"

int Organizm::GetInicjatywa() const {
    return inicjatywa;
}
int Organizm::GetX() const {
    return X;
}
int Organizm::GetY() const {
    return X;
}
void Organizm::SetX(int i) {
    X = i;
}
void Organizm::SetY(int i) {
    Y = i;
}
int Organizm::GetSila() const {
    return sila;
}
void Organizm::SetSila(int x) {
    sila = x;
}
