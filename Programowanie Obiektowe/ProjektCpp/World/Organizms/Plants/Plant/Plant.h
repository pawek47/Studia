//
// Created by Paweł Lipiak on 06/04/2026.
//

#ifndef PROJEKTCPP_ROSLINA_H
#define PROJEKTCPP_ROSLINA_H
#include "../../Organizm/Organizm.h"


class Plant : public Organizm{
public:
    Plant();
    bool DidHeReturnAttack(Organizm *attacker) const override {
        return false;
    };
    void Action() override {
        age++;
    };
    bool IsHeAnimal() const override {
        return false;
    }
};



#endif //PROJEKTCPP_ROSLINA_H
