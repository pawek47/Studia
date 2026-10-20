//
// Created by Paweł Lipiak on 19/04/2026.
//

#ifndef PROJEKTCPP_SHEEP_H
#define PROJEKTCPP_SHEEP_H
#include "../../Animals/Animal/Animal.h"


class Sheep : public Animal {
public:
    Sheep(World *world);
    Sheep(World *world, int x, int y);
    void Draw() const override;
    std::string GetNameWhenDead() const override {
        return "Owce";
    }
    Organizm* CreateOffSpring(int x, int y) override { return new Sheep(world, x, y); }
    std::string GetNameWhenWon() const override{
        return "Owca";
    }
};



#endif //PROJEKTCPP_SHEEP_H
