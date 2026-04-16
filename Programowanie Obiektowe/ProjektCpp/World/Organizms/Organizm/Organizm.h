//
// Created by Paweł Lipiak on 06/04/2026.
//
#include "../../World/World.h"
#ifndef PROJEKTCPP_ORGANIZM_H
#define PROJEKTCPP_ORGANIZM_H


class Organizm {
protected:
    int strength;
    int initiative;
    int x,y;
    World* world;
public:
    virtual void Action() const=0;
    virtual void Draw() const=0;
    virtual void Colision(Organizm* attacker) const=0;
    int GetStrengh() const;
    int GetInitiative() const;
    int GetX() const;
    int GetY() const;
    void SetStrengh(int x);
    void SetX(int x);
    void SetY(int y);
};


#endif //PROJEKTCPP_ORGANIZM_H
