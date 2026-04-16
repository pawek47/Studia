#ifndef PROJEKTCPP_SWIAT_H
#define PROJEKTCPP_SWIAT_H

#include <vector>
class Organizm;
class World {
private:
    int width;
    int height;
public:
    void ActionOrder();
    bool EndGame = false;
    int getch() const;
    void CreateOrganizm(Organizm *org);
    void HandleInput();
    bool CheckIfSomeonesHere(int y, int x) const;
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
    void DrawWorld() const;
};

#endif