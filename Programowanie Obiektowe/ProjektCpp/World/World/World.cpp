#include "World.h"
#include "../Organizms/Organizm/Organizm.h"
#include <iostream>
#include <vector>
#include <termios.h>
#include <unistd.h>
#include "../Organizms/Animals/Human/Human.h"

#define adjustment 1
using namespace std;
World::World(int szerokosc, int wysokosc) {
    width = szerokosc;
    height = wysokosc;
    int totalWidth = width + adjustment + 1;
    int totalHeight = height + adjustment + 1;
    plansza.resize(totalHeight, std::vector<Organizm*>(totalWidth, nullptr));
}
World::~World() {
    for (int i=0; i<organizms.size(); i++) {
        delete organizms[i];
    }
}
int World::getch() const{
    int ch;
    struct termios oldt, newt;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;

    newt.c_lflag &= ~(ICANON | ECHO);

    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    return ch;
}

void World::ActionOrder()  {
    std::sort(organizms.begin(), organizms.end(),
    [](Organizm* a, Organizm* b) {
        if (a->GetInitiative() == b->GetInitiative()) {
            return a->GetAge() > b->GetAge();
        }
        return a->GetInitiative() > b->GetInitiative();
    }
);
    for (int i=0; i<organizms.size(); i++) {
        if (!organizms[i]->isDead) {
            organizms[i]->Action();
        }
    }
    int size = organizms.size();
    for (int i=0; i<size;) {
        if (organizms[i]->isDead) {
            delete organizms[i];
            organizms.erase(organizms.begin() + i);
        }
        else {
            i++;
        }
    }
}

void World::HandleInput() {
    logs.clear();
    bool rightKey = false;
    char key;
    while (!rightKey) {
        key = getch();
        if (key == 27 && human != nullptr) {
            int second = getch();
            if (second == 91) {
                int third = getch();
                switch (third) {
                    case 'A':
                        human->DidHeMove = true;
                        human->SetDirection(0);
                        break;
                    case 'B':
                        human->DidHeMove = true;
                        human->SetDirection(1);
                        break;
                    case 'C':
                        human->DidHeMove = true;
                        human->SetDirection(3);
                        break;
                    case 'D':
                        human->DidHeMove = true;
                        human->SetDirection(2);
                        break;
                }
            }
        }
        else {
            switch (key) {
                case 'n':
                    this->ActionOrder();
                    turn++;
                    rightKey = true;
                    break;
                case 'q':
                    rightKey = true;
                    this->EndGame = true;
                    break;
                case 'x':
                    if (human != nullptr) {
                        if (human->CanHeTurnOnAbility && !human->AlzursShieldSwitch) {
                            human->AlzursShieldSwitch = true;
                            human->CanHeTurnOnAbility = false;
                            logs.push_back("Czlowiek wlaczyl umiejetnosc: Tarcza Alzura");
                        }
                    }
                    break;
                default:
                    break;
            }
        }
    }
}
void World::DrawWorld() const {
    system("clear");
    std::cout <<"\033[1m" << "Pawel Lipiak, s208448" << "   Turn: " << turn << std::endl;
    for (int y = 0; y <= height + adjustment; y++) {
        for (int x = 0; x <= width + adjustment; x++) {
            if ((y == height + adjustment || y==0) && x != width + adjustment) {
                cout<<"-";
            }
            else if (y == 0 && x == width+adjustment) {
                std::cout<<"-";
                 std::cout << "  " << "\033[1m" << "LOGI:" << "\033[0m";
            }
            else if (x == width + adjustment || x == 0) {
                cout<<"|";
            }
            else if (plansza[y][x] != nullptr) {
                plansza[y][x]->Draw();
            }
            else if (plansza[y][x] == nullptr) {
                cout<<" ";
            }
        }
        if (y >= 1 && (y-1) < (int)logs.size()) cout << "  " << logs[y-1];

        cout<<endl;
    }
    std::cout<<"\033[1m" << "LEGENDA: "<<"\033[0m" << std::endl;
    std::cout << "@ - Czlowiek, A - Antylopa, S - Owca, U - Guarana, T - Zolw" <<std::endl;
    std::cout << "H - Barszcz Sosnowskiego, M - Mlecz, B - Wilcze Jagody, G - Trawa, W - Wilk, F - Lis" << std::endl;
}
void World::CreateOrganizm(Organizm* org) {
    organizms.push_back(org);
    plansza[org->GetY()][org->GetX()] = org;
    if (dynamic_cast<Human*>(org) != nullptr) {
        human = dynamic_cast<Human*>(org);
    }
}
bool World::CheckIfSomeonesHere(int y, int x) const {
    if (plansza[y][x] != nullptr) {
        return true;
    }
    else {
        return false;
    }
}
