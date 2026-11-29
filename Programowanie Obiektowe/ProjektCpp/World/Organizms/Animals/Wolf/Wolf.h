//
// Created by Paweł Lipiak on 16/04/2026.
//

#ifndef PROJEKTCPP_WOLF_H
#define PROJEKTCPP_WOLF_H
#include "../Animal/Animal.h"
#include "../../../Organizms/Organizm/Organizm.h"
class Organizm;
class Wolf : public Animal{
public:
    Wolf(World* world);
    Wolf(World* world, int x, int y);
    void Draw() const override;
    bool DidHeReturnAttack(Organizm* attacker) const override;
    std::string GetNameWhenDead() const override {
        return "Wilka";
    }
    Organizm* CreateOffSpring(int x, int y) override { return new Wolf(world, x, y); }
    std::string GetNameWhenWon() const override{
        return "Wilk";
    }
};



#endif //PROJEKTCPP_WOLF_H
