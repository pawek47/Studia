#define _CRT_SECURE_NO_WARNINGS
#define NANO 1000000000.0
#include <fstream>
#include <iostream>
#include <windows.h>
#include "game.h"
#include <chrono>
using namespace std;
void Clear()
{
    system("cls");
}
void ShowConsoleCursor(bool showFlag)
{
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO     cursorInfo;

    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = showFlag; // set the cursor visibility
    SetConsoleCursorInfo(out, &cursorInfo);
}
int LoadGameConfig(GameConfig* cfg)
{
    std::memset(cfg, 0, sizeof(GameConfig));

    FILE* f = std::fopen("config.txt", "r");
    if (!f) return 0;

    char line[256];

    while (std::fgets(line, sizeof(line), f))
    {
        if (line[0] == '\0' || line[0] == '#')
            continue;

        if (std::strncmp(line, "MAP_WIDTH=", 10) == 0)
        {
            cfg->mapWidth = std::atoi(line + 10);
        }
        else if (std::strncmp(line, "MAP_HEIGHT=", 11) == 0)
        {
            cfg->mapHeight = std::atoi(line + 11);
        }
        else if (std::strncmp(line, "STAR_QUOTA=", 11) == 0)
        {
            cfg->starQuota = std::atoi(line + 11);
        }
        else if (std::strncmp(line, "TIME_LIMIT=", 11) == 0)
        {
            cfg->timeLimit = std::atoi(line + 11);
        }
        else if (std::strncmp(line, "STAR_SPAWN_INTERVAL=", 21) == 0)
        {
            cfg->starSpawnInterval = std::atoi(line + 21);
        }
        else if (std::strncmp(line, "HUNTER_SPAWN_INTERVAL=", 23) == 0)
        {
            cfg->hunterSpawnInterval = std::atoi(line + 23);
        }
        else if (std::strncmp(line, "SEED=", 5) == 0)
        {
            cfg->seed = std::atoi(line + 5);
        }
        else if (std::strncmp(line, "HUNTER_TYPE=", 12) == 0)
        {
            if (cfg->hunterCount >= MAX_HUNTER_TYPES)
                continue; // albo przerwij z błędem

            HunterConfig h{};
            // parsujemy całą linię po ';'
            char buffer[256];
            std::strncpy(buffer, line, sizeof(buffer) - 1);
            buffer[sizeof(buffer) - 1] = '\0';

			char* token = std::strtok(buffer, ";"); // strtok dojezdza do pierwszego ';' i zwraca wskaznik na poczatek linii i zastepuje ';' na '\0'
            while (token)
            {

                if (std::strncmp(token, "HUNTER_TYPE=", 12) == 0)
                {
                    h.type = std::atoi(token + 12);
                }
                else if (std::strncmp(token, "SHAPE=", 6) == 0)
                {
                    int w = 0, hgt = 0;
                    std::sscanf(token + 6, "%dx%d", &w, &hgt);
                    h.shapeWidth = w;
                    h.shapeHeight = hgt;
                }
                else if (std::strncmp(token, "SPEED=", 6) == 0)
                {
                    h.speed = std::atoi(token + 6);
                }
                else if (std::strncmp(token, "BOUNCES=", 8) == 0)
                {
                    h.bounces = std::atoi(token + 8);
                }
                else if (std::strncmp(token, "DAMAGE=", 7) == 0)
                {
                    h.damage = std::atoi(token + 7);
                }

                token = std::strtok(nullptr, ";");
            }

            cfg->hunters[cfg->hunterCount++] = h;
        }
        // inne linie możesz zignorować albo obsłużyć później
    }

    std::fclose(f);
    return 1;
}

int main()
{
    GameConfig cfg;
    if (!LoadGameConfig(&cfg))
    {
        cout<< "Failed to load game configuration." << endl;
        return 1;
	}
	srand(cfg.seed);
    InitializeGame(cfg);
    ShowConsoleCursor(false);
    std::chrono::high_resolution_clock::time_point prev_time;
    prev_time = std::chrono::high_resolution_clock::now();
    double duration;
    while(true){
        // duration - ilosc czasu w nanosekundach miedzy wywolaniami
        long long duration_nano = (std::chrono::high_resolution_clock::now() - prev_time).count();
        duration = duration_nano / NANO;
        prev_time = std::chrono::high_resolution_clock::now();
		gotoXY(0, 0);
        UpdateTick(duration); // duration w sekundach
       
    }
	cout << "Game Over!, time is up!" << endl;
}

