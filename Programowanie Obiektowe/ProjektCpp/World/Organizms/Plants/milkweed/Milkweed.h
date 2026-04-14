//
// Created by Paweł Lipiak on 06/04/2026.
//

#ifndef PROJEKTCPP_MLECZ_H
#define PROJEKTCPP_MLECZ_H
#include "../../roslina.h"


class Mlecz : public Roslina{
public:
    Mlecz();
    void Kolizja(Organizm* atakujacy) const override;
    void Akcja() const override;
    void Rysuj() const override;
};



#endif //PROJEKTCPP_MLECZ_H
