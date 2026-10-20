#ifndef PROJEKTCPP_SWIAT_H
#define PROJEKTCPP_SWIAT_H
#include <vector>
class Human;
class Organizm;
class World {
private:
    int turn = 0;
    Human* human = nullptr;
    int width;
    int height;
public:
    void ActionOrder();
    int getch() const;
    void CreateOrganizm(Organizm *org);
    void HandleInput();
    bool EndGame = false;
    bool CheckIfSomeonesHere(int y, int x) const;
    std::vector<std::vector<Organizm*>> plansza;
    std::vector<Organizm*> organizms;
    std::vector<std::string> logs;
    World(int width, int height);
    ~World();
    int GetWidth() const {
        return width;
    }
    int GetHeight() const {
        return height;
    }
    void DrawWorld() const;
    int GetTurn() const {
        return turn;
    }
};

#endif