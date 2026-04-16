//
// Created by Paweł Lipiak on 06/04/2026.
//

#ifndef PROJEKTCPP_MLECZ_H
#define PROJEKTCPP_MLECZ_H
#include "../Plant/Plant.h"


class Milkweed : public Plant{
public:
    Milkweed(World& world);
    void Colision(Organizm* atakujacy) const override;
    void Action() const override;
    void Draw() const override;
    enum Direction {
        UP,
        LEFT,
        RIGHT,
        DOWN
    };
};



#endif //PROJEKTCPP_MLECZ_H
