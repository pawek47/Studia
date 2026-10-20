//
// Created by Paweł Lipiak on 06/04/2026.
//
#include "../../World/World.h"

#ifndef PROJEKTCPP_ORGANIZM_H
#define PROJEKTCPP_ORGANIZM_H

class World;
class Organizm {
protected:
    int strength;
    int initiative;
    int x,y;
    int age;
    World* world;
public:
    virtual bool DidHeReturnAttack(Organizm* attacker) const = 0;
    virtual bool IsHeAnimal() const = 0;
    virtual std::string GetNameWhenDead() const = 0;
    virtual std::string GetNameWhenWon() const=0;
    bool isDead = false;
    virtual void Action()=0;
    virtual void Draw() const=0;
    virtual void Colision(Organizm* attacker)=0;
    int GetAge() const;
    void SetAge(int newAge);
    int GetStrengh() const;
    int GetInitiative() const;
    int GetX() const;
    int GetY() const;
    void IncreaseStrengh(int x);
    void SetX(int x);
    void SetY(int y);
    void GenerateCoordinates(World* world, Organizm* org);
};


#endif //PROJEKTCPP_ORGANIZM_H
