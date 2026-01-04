#define _CRT_SECURE_NO_WARNINGS
#define NANO 1000000000.0
#include <fstream>
#include <iostream>
#include "game.h"
#include <chrono>
#include "readcfg.h"
using namespace std;
int main()
{
    GameConfig cfg;
    if (!LoadGameConfig(&cfg))
    {
        cout << "Failed to load game configuration." << endl;
        return 1;
    }
    srand(cfg.seed);
    InitializeGame(cfg);
    int Q = 1;
    std::chrono::high_resolution_clock::time_point prev_time;
    prev_time = std::chrono::high_resolution_clock::now();
    double duration;
    while (Q) {
        // duration - ilosc czasu w nanosekundach miedzy wywolaniami
        long long duration_nano = (std::chrono::high_resolution_clock::now() - prev_time).count();
        duration = duration_nano / NANO;
        prev_time = std::chrono::high_resolution_clock::now();
        gotoXY(0, 0);
        Q = UpdateTick(duration); // duration w sekundach

    }
    EndGame();
}
