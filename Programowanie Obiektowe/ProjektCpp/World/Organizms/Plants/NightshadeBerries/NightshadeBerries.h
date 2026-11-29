//
// Created by Paweł Lipiak on 06/04/2026.
//

#ifndef PROJEKTCPP_WILCZEJAGODY_H
#define PROJEKTCPP_WILCZEJAGODY_H
#include "../../Plants/Plant/Plant.h"



class NightshadeBerries : public Plant{
public:
    NightshadeBerries(World* world);
    void Draw() const override;
    void Colision(Organizm* attacker) override;
    std::string GetNameWhenDead() const override {
        return "Wilcze Jagody";
    }
    std::string GetNameWhenWon() const override{
        return "Wilcze Jagody";
    }
};



#endif //PROJEKTCPP_WILCZEJAGODY_H
