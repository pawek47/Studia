//
// Created by Paweł Lipiak on 21/04/2026.
//

#include "Human.h"
Human::Human(World* world) {
    this->world = world;
    this->strength = 5;
    this->initiative = 4;
    this->GenerateCoordinates(world, this);
    world->CreateOrganizm(this);
}
void Human::Action() {

}

int Human::GetDirection() const {
    return this->direction;
}

void Human::SetDirection(Direction direction) {
    this->direction = direction;
}
