//
// Created by Paweł Lipiak on 06/04/2026.
//

#ifndef PROJEKTCPP_MLECZ_H
#define PROJEKTCPP_MLECZ_H
#include "../../Plants/Plant/Plant.h"



class World;
class Organizm;

class Milkweed : public Plant{
public:
    Milkweed(World* world, int x, int y);
    Milkweed(World* world);
    void Colision(Organizm* attacker) override;
    void Action() override;
    void Draw() const override;
    std::string GetNameWhenDead() const override {
        return "Mlecza";
    }
    std::string GetNameWhenWon() const override{
        return "Mlecz";
    }
    enum Direction {
        UP,
        LEFT,
        RIGHT,
        DOWN
    };
};



#endif //PROJEKTCPP_MLECZ_H
