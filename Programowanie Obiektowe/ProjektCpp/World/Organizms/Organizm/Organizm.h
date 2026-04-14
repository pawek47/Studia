//
// Created by Paweł Lipiak on 06/04/2026.
//
#include "../../Swiat/Swiat.h"
#ifndef PROJEKTCPP_ORGANIZM_H
#define PROJEKTCPP_ORGANIZM_H


class Organizm {
protected:
    int sila;
    int inicjatywa;
    int X,Y;
    Swiat* swiat;
public:
    virtual void Akcja() const=0;
    virtual void Rysuj() const=0;
    virtual void Kolizja(Organizm* atakujacy) const=0;
    int GetSila() const;
    int GetInicjatywa() const;
    int GetX() const;
    int GetY() const;
    void SetSila(int x);
    void SetX(int x);
    void SetY(int y);
};


#endif //PROJEKTCPP_ORGANIZM_H
