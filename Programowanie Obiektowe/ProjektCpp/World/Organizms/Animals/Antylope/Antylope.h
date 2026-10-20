//
// Created by Paweł Lipiak on 19/04/2026.
//

#ifndef PROJEKTCPP_ANTYLOPE_H
#define PROJEKTCPP_ANTYLOPE_H
#include "../Animal/Animal.h"
#include <iostream>
using namespace std;

class Antylope : public Animal {
public:
    Antylope(World *world);
    Antylope(World* world, int x, int y);
    void Draw() const override;
    void Action() override;
    void Colision(Organizm *attacker) override;
    std::string GetNameWhenDead() const override {
        return "Antylope";
    }
    std::string GetNameWhenWon() const override{
        return "Antylopa";
    }
    Organizm* CreateOffSpring(int x, int y) override { return new Antylope(world, x, y); }
};



#endif //PROJEKTCPP_ANTYLOPE_H
