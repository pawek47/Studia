//
// Created by Paweł Lipiak on 06/04/2026.
//

#ifndef PROJEKTCPP_WILCZEJAGODY_H
#define PROJEKTCPP_WILCZEJAGODY_H
#include "../Plant/Plant.h"


class NightshadeBerries : public Plant{
public:
    NightshadeBerries();
    void Action() const override;
    void Draw() const override;
    void Colision(Organizm* ) const override;
};



#endif //PROJEKTCPP_WILCZEJAGODY_H
