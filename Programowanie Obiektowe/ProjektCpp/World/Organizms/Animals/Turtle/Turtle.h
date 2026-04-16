//
// Created by Paweł Lipiak on 16/04/2026.
//

#ifndef PROJEKTCPP_TURTLE_H
#define PROJEKTCPP_TURTLE_H
#include "../../../Organizms/Animals/Animal/Animal.h"


class Turtle : public Animal {
public:
    Turtle(World* world);
    void Action() override;
    void Draw() const override;
    bool DidHeReturnAttack(Organizm* attacker) const override;
};



#endif //PROJEKTCPP_TURTLE_H
