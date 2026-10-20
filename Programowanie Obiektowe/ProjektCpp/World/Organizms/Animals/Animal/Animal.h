//
// Created by Paweł Lipiak on 06/04/2026.
//

#ifndef PROJEKTCPP_ZWIERZE_H
#define PROJEKTCPP_ZWIERZE_H

#include "../../Organizm/Organizm.h"


class Animal : public Organizm{
protected:
    enum Direction {
        UP,
        DOWN,
        LEFT,
        RIGHT
    };
public:
    Animal();
    void Colision(Organizm *attacker) override;
    void Action() override;
    bool DidHeReturnAttack(Organizm *attacker) const override {
        return false;
    };
    virtual Organizm* CreateOffSpring(int x, int y) = 0;
    bool IsHeAnimal() const override {
        return true;
    }
};



#endif //PROJEKTCPP_ZWIERZE_H
