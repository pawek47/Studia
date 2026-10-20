#include <iostream>
#include "../World/World.h"
#include "../Organizms/Plants/milkweed/Milkweed.h"
#include "../Organizms/Plants/NightshadeBerries/NightshadeBerries.h"
#include "../Organizms/Plants/Guarana/Guarana.h"
#include "../Organizms/Animals/Fox/Fox.h"
#include "../Organizms/Animals/Turtle/Turtle.h"
#include "../Organizms/Animals/Wolf/Wolf.h"
#include "../Organizms/Animals/Sheep/Sheep.h"
#include "../Organizms/Animals/Antylope/Antylope.h"
#include "../Organizms/Animals/Human/Human.h"
#include "../Organizms/Plants/Sosnowski hogweed/SosnowskiHogweed.h"
using namespace std;
#define HEIGHT 20
#define WIDTH 20

int main() {
    srand(time(NULL));
    World* world = new World(WIDTH, HEIGHT);
    Milkweed* m1 = new Milkweed(world);
    NightshadeBerries* b1 = new NightshadeBerries(world);
    Guarana* g1 = new Guarana(world);
    Guarana* g2 = new Guarana(world);
    Turtle* t1 = new Turtle(world);
    Turtle* t2 = new Turtle(world);
    Wolf* w1 = new Wolf(world);
    Wolf* w2 = new Wolf(world);
    Fox* f1 = new Fox(world);
    Fox* f2 = new Fox(world);
    Fox* f3 = new Fox(world);
    Sheep* sheep = new Sheep(world);
    Sheep* sheep2 = new Sheep(world);
    Sheep* sheep3 = new Sheep(world);
    Sheep* sheep4 = new Sheep(world);
    Antylope* ant1 = new Antylope(world, 20, 19);
    Antylope* ant2 = new Antylope(world, 19,20);
    Antylope* ant3 = new Antylope(world, 19,19);
    Antylope* ant4 = new Antylope(world, 20,20);
    Human* h1 = new Human(world);
    SosnowskiHogweed* s1 = new SosnowskiHogweed(world, 2, 2);
    SosnowskiHogweed* s2 = new SosnowskiHogweed(world, 1, 1);
    SosnowskiHogweed* s3 = new SosnowskiHogweed(world, 2, 1);
    SosnowskiHogweed* s4 = new SosnowskiHogweed(world, 1, 2);
    while (!world->EndGame) {
        world->DrawWorld();
        world->HandleInput();
    }
    delete world;
}
