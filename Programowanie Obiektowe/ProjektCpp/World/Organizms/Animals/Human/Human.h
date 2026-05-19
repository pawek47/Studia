//
// Created by Paweł Lipiak on 21/04/2026.
//

#ifndef PROJEKTCPP_HUMAN_H
#define PROJEKTCPP_HUMAN_H
#include "../Animal.h"


class Human : public Animal{
protected:
    Direction direction;
public:
    Human(World* world);
    void Draw() const override;
    void Colision(Organizm* attacker) override;
    void Action() override;
    int GetDirection() const;
    void SetDirection(Direction direction);
};



#endif //PROJEKTCPP_HUMAN_H
