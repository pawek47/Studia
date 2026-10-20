//
// Created by Paweł Lipiak on 16/04/2026.
//

#ifndef PROJEKTCPP_GRASS_H
#define PROJEKTCPP_GRASS_H
#include "../../Plants/Plant/Plant.h"


class Grass : public Plant{
public:
    Grass(World* world);
    void Draw() const override;
    void Colision(Organizm* attacker) override;
    std::string GetNameWhenDead() const override {
        return "Trawe";
    }
    std::string GetNameWhenWon() const override{
        return "Trawa";
    }
};



#endif //PROJEKTCPP_GRASS_H
