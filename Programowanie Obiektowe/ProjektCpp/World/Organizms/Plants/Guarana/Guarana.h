//
// Created by Paweł Lipiak on 16/04/2026.
//

#ifndef PROJEKTCPP_GUARANA_H
#define PROJEKTCPP_GUARANA_H
#include "../../Plants/Plant/Plant.h"



class Guarana : public Plant{
public:
    Guarana(World* world);
    void Draw() const override;
    void Colision(Organizm* attacker) override;
    std::string GetNameWhenDead() const override {
        return "Guarane";
    }
    std::string GetNameWhenWon() const override{
        return "Guarana";
    }
};



#endif //PROJEKTCPP_GUARANA_H
