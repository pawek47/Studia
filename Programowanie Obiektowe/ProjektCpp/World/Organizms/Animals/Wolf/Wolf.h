//
// Created by Paweł Lipiak on 16/04/2026.
//

#ifndef PROJEKTCPP_WOLF_H
#define PROJEKTCPP_WOLF_H
#include "../Animal/Animal.h"
#include "../../../Organizms/Organizm/Organizm.h"
class Organizm;
class Wolf : public Animal{
public:
    Wolf(World* world);
    void Draw() const override;
    bool DidHeReturnAttack(Organizm* attacker) const override;
};



#endif //PROJEKTCPP_WOLF_H
