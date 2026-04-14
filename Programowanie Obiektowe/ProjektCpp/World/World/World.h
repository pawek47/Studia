#ifndef PROJEKTCPP_SWIAT_H
#define PROJEKTCPP_SWIAT_H
#include <vector>
class World {
private:
    int width;
    int height;

public:
    Organizm CreateOrganizm(organizm *org, int x, int y);
    vector<Organizm*> organizms;
    World(int width, int height);
    ~World();

    void MakeTurn();
    void DrawWorld() const;
};

#endif