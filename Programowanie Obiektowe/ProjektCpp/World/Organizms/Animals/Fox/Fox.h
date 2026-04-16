//
// Created by Paweł Lipiak on 16/04/2026.
//

#ifndef PROJEKTCPP_FOX_H
#define PROJEKTCPP_FOX_H
#include "../Animal/Animal.h"


class Fox : public Animal{
public:
    Fox(World *world);
    void Action() override;
    void Draw() const override;
};



#endif //PROJEKTCPP_FOX_H
