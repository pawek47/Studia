//
// Created by Paweł Lipiak on 16/04/2026.
//

#ifndef PROJEKTCPP_FOX_H
#define PROJEKTCPP_FOX_H
#include "../Animal/Animal.h"


class Fox : public Animal{
public:
    Fox(World *world);
    Fox(World* world, int x, int y);
    void Action() override;
    Organizm* CreateOffSpring(int x, int y) override { return new Fox(world, x, y); }
    void Draw() const override;
    std::string GetNameWhenDead() const override {
        return "Lisa";
    }
    std::string GetNameWhenWon() const override{
        return "Lis";
    }
};



#endif //PROJEKTCPP_FOX_H
