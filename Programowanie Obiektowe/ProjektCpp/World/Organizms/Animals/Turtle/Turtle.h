//
// Created by Paweł Lipiak on 16/04/2026.
//

#ifndef PROJEKTCPP_TURTLE_H
#define PROJEKTCPP_TURTLE_H
#include "../../../Organizms/Animals/Animal/Animal.h"


class Turtle : public Animal {
public:
    Turtle(World* world);
    Turtle(World* world, int x, int y);
    void Action() override;
    void Draw() const override;
    bool DidHeReturnAttack(Organizm* attacker) const override;
    std::string GetNameWhenDead() const override {
        return "Zolwia";
    }
    Organizm* CreateOffSpring(int x, int y) override { return new Turtle(world, x, y); }
    std::string GetNameWhenWon() const override{
        return "Zolw";
    }
};


#endif //PROJEKTCPP_TURTLE_H
