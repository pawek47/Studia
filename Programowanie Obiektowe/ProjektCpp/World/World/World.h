#ifndef PROJEKTCPP_SWIAT_H
#define PROJEKTCPP_SWIAT_H
#include <vector>
class Organizm;
class World {
private:
    int width;
    int height;
public:
    void CreateOrganizm(Organizm *org) const;
    std::vector<std::vector<Organizm*>> plansza;
    std::vector<Organizm*> organizms;
    World(int width, int height);
    ~World();
    int GetWidth() const {
        return width;
    }
    int GetHeight() const {
        return height;
    }
    void MakeTurn();
    void DrawWorld() const;
};

#endif