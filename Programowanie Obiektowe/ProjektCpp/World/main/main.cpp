#include <iostream>
#include "../World/World.h"
using namespace std;
#define adjustment 1
#define HEIGHT 20
#define WIDTH 20
int main() {
    srand(time(NULL));
    World* world = new World(WIDTH, HEIGHT);

}
