//
// Created by Paweł Lipiak on 21/04/2026.
//

#ifndef PROJEKTCPP_SOSNOWSKIHOGWEED_H
#define PROJEKTCPP_SOSNOWSKIHOGWEED_H
#include "../Plant/Plant.h"


class SosnowskiHogweed : public Plant{
public:
    SosnowskiHogweed(World *world);
    SosnowskiHogweed(World* world, int x, int y);
    void Draw() const override;
    void Colision(Organizm *attacker) override;
    void Action() override;
    std::string GetNameWhenDead() const override {
        return "Barszcz Sosnowskiego";
    }
    std::string GetNameWhenWon() const override{
        return "Barszcz Sosnowskiego";
    }
};



#endif //PROJEKTCPP_SOSNOWSKIHOGWEED_H
