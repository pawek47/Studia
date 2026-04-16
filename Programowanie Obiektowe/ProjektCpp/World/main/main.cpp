#include <iostream>
#include "../World/World.h"
#include "../Organizms/Plants/milkweed/Milkweed.h"
#include "../Organizms/Plants/NightshadeBerries/NightshadeBerries.h"
#include "../Organizms/Plants/Guarana/Guarana.h"
#include "../Organizms/Animals/Fox/Fox.h"
#include "../Organizms/Animals/Turtle/Turtle.h"
#include "../Organizms/Animals/Wolf/Wolf.h"

using namespace std;
#define HEIGHT 20
#define WIDTH 20

int main() {
    srand(time(NULL));
    World* world = new World(WIDTH, HEIGHT);
    Milkweed* m1 = new Milkweed(world);
    NightshadeBerries* b1 = new NightshadeBerries(world);
    Guarana* g1 = new Guarana(world);
    Turtle* t1 = new Turtle(world);
    Wolf* w1 = new Wolf(world);
    Fox* f1 = new Fox(world);
    while (!world->EndGame) {
        world->DrawWorld();
        world->HandleInput();
    }
    delete world;
}
