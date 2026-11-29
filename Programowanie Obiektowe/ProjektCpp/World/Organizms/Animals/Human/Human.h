//
// Created by Paweł Lipiak on 21/04/2026.
//

#ifndef PROJEKTCPP_HUMAN_H
#define PROJEKTCPP_HUMAN_H
#include "../Animal/Animal.h"


class Human : public Animal{
protected:
    Direction direction;
    int turnsSinceShield = 0;
    int shieldCooldown = 0;
public:
    Human(World* world);
    void Draw() const override;
    void Colision(Organizm* attacker) override;
    void Action() override;
    int GetDirection() const;
    void SetDirection(int direction);
    bool DidHeMove = false;
    bool AlzursShieldSwitch = false;
    bool ShouldHeHaveCooldown = false;
    bool CanHeTurnOnAbility = true;
    int GetShieldCooldown() const {
        return shieldCooldown;
    };
    Organizm* CreateOffSpring(int x, int y) override { return nullptr; }
    int GetTurnsSinceShield() const {
        return turnsSinceShield;
    }
    std::string GetNameWhenDead() const override {
        return "Czlowieka";
    }
    std::string GetNameWhenWon() const override{
        return "Czlowiek";
    }
};



#endif //PROJEKTCPP_HUMAN_H
