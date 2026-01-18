#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

extern "C" {
#include "./SDL2-2.0.10/include/SDL.h"
#include "./SDL2-2.0.10/include/SDL_main.h"
}

#define SCREEN_WIDTH	640
#define SCREEN_HEIGHT	480

// --- STAŁE GRY ---
#define PLAYER_SPEED    200.0
#define PLAYER_DASH_SPEED 400.0
#define ENEMY_SPEED     80.0
#define FLOOR_Y         230
#define DASH_TIME_WINDOW 0.3

// --- FUNKCJE RYSOWANIA ---

void DrawString(SDL_Surface* screen, int x, int y, const char* text, SDL_Surface* charset) {
    int px, py, c;
    SDL_Rect s, d;
    s.w = 8; s.h = 8; d.w = 8; d.h = 8;
    while (*text) {
        c = *text & 255;
        px = (c % 16) * 8;
        py = (c / 16) * 8;
        s.x = px; s.y = py;
        d.x = x; d.y = y;
        SDL_BlitSurface(charset, &s, screen, &d);
        x += 8; text++;
    };
};

void DrawSurface(SDL_Surface* screen, SDL_Surface* sprite, int x, int y) {
    SDL_Rect dest;
    dest.x = x - sprite->w / 2;
    dest.y = y - sprite->h / 2;
    dest.w = sprite->w;
    dest.h = sprite->h;
    SDL_BlitSurface(sprite, NULL, screen, &dest);
};

// Funkcja do rysowania animacji (Sprite Sheet) Z ZABEZPIECZENIEM
void DrawAnim(SDL_Surface* screen, SDL_Surface* sprite, int x, int y, int frameIndex, int frameW, int frameH) {
    SDL_Rect src, dest;
    int maxFrames = sprite->w / frameW;

    if (frameIndex >= maxFrames) {
        frameIndex = maxFrames - 1;
    }
    if (frameIndex < 0) frameIndex = 0;

    src.x = frameIndex * frameW;
    src.y = 0;
    src.w = frameW;
    src.h = frameH;

    dest.x = x - frameW / 2;
    dest.y = y - frameH / 2;
    dest.w = frameW;
    dest.h = frameH;

    SDL_BlitSurface(sprite, &src, screen, &dest);
};

void DrawPixel(SDL_Surface* surface, int x, int y, Uint32 color) {
    if (x < 0 || x >= surface->w || y < 0 || y >= surface->h) return;
    int bpp = surface->format->BytesPerPixel;
    Uint8* p = (Uint8*)surface->pixels + y * surface->pitch + x * bpp;
    *(Uint32*)p = color;
};

void DrawLine(SDL_Surface* screen, int x, int y, int l, int dx, int dy, Uint32 color) {
    for (int i = 0; i < l; i++) {
        DrawPixel(screen, x, y, color);
        x += dx; y += dy;
    };
};

void DrawRectangle(SDL_Surface* screen, int x, int y, int l, int k, Uint32 outlineColor, Uint32 fillColor) {
    int i;
    DrawLine(screen, x, y, k, 0, 1, outlineColor);
    DrawLine(screen, x + l - 1, y, k, 0, 1, outlineColor);
    DrawLine(screen, x, y, l, 1, 0, outlineColor);
    DrawLine(screen, x, y + k - 1, l, 1, 0, outlineColor);
    for (i = y + 1; i < y + k - 1; i++)
        DrawLine(screen, x + 1, i, l - 2, 1, 0, fillColor);
};

// --- STRUKTURY DANYCH ---

enum AppState { MENU, GAME, GAME_OVER, WIN, INPUT_NAME };

struct Enemy {
    double x, y;
    double w, h;
    int active;
    int type; // 0 = Chaser, 1 = Charger
    int hp;

    // Stany logiczne
    double stunTimer;
    int isAttacking;
    double attackTimer;
    double attackCooldown;

    // Nowe stany animacji
    int isHurt;
    double hurtTimer;
    int isDying;
    double deathTimer;
};

struct Player {
    double x, y;
    SDL_Surface* bmp; // Podstawowy sprite (walk/idle)
    int score;

    // Atak
    int isAttacking;
    double attackTimer;
    int attackType;

    // Ruch
    int direction;
    int hp;
    int maxHp;
    double hitCooldown;

    // Nowe stany animacji
    int isHurt;
    double hurtAnimTimer;

    // --- SYSTEM COMBO I MNOŻNIK ---
    int comboHits;
    int comboMultiplier;
    double comboWindow;

    // --- INPUT BUFFER (Bufor wejściowy) ---
    int inputBuffer[5];
    double inputTimes[5];
    int inputCount;

    // Dash variables
    int lastKey;
    double lastKeyTime;
    int isDashing;
    double dashTimer;
};

struct GameState {
    AppState state;
    double worldTime;
    double stageTime;
    Player player;
    Enemy* enemies;
    int enemyCount;
    double cameraX;
    double stageWidth;
    char playerName[32];
    int nameLen;
};

struct HighScoreEntry {
    char name[32];
    int score;
};

// --- LOGIKA GRY (Pomocnicze) ---

void AddInput(Player* p, int key, double time) {
    for (int i = 0; i < 4; i++) {
        p->inputBuffer[i] = p->inputBuffer[i + 1];
        p->inputTimes[i] = p->inputTimes[i + 1];
    }
    p->inputBuffer[4] = key;
    p->inputTimes[4] = time;
}

int CheckComboSequence(Player* p, double currentTime) {
    double tolerance = 1.0;
    if (p->inputBuffer[4] == SDLK_z &&
        p->inputBuffer[3] == SDLK_z &&
        p->inputBuffer[2] == SDLK_z) {

        if (currentTime - p->inputTimes[2] < tolerance) {
            return 1; // Wykryto combo "Triple Z"
        }
    }
    return 0;
}

int CheckCollision(double x1, double y1, double w1, double h1,
    double x2, double y2, double w2, double h2) {
    if (fabs(x1 - x2) > (w1 + w2) / 2) return 0;
    if (fabs(y1 - y2) > 15) return 0; // Tolerancja głębi (Y)
    return 1;
}

void FreeGame(GameState* game) {
    if (game->enemies != NULL) {
        free(game->enemies);
        game->enemies = NULL;
    }
}

int LoadLevel(GameState* game, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) return 0;

    int declaredEnemies = 0;
    if (fscanf(file, "%lf %d", &game->stageWidth, &declaredEnemies) != 2) {
        fclose(file);
        return 0;
    }

    game->enemyCount = declaredEnemies;
    if (game->enemyCount > 0) {
        game->enemies = (Enemy*)malloc(sizeof(Enemy) * game->enemyCount);
        if (game->enemies == NULL) {
            fclose(file);
            return 0;
        }
    }
    else {
        game->enemies = NULL;
    }

    for (int i = 0; i < game->enemyCount; i++) {
        int type;
        double x, y;
        if (fscanf(file, "%d %lf %lf", &type, &x, &y) == 3) {
            game->enemies[i].type = type;
            game->enemies[i].x = x;
            game->enemies[i].y = y;
            game->enemies[i].w = 30;
            game->enemies[i].h = 60;
            game->enemies[i].active = 1;
            game->enemies[i].hp = 50;

            // Reset stanów
            game->enemies[i].stunTimer = 0;
            game->enemies[i].isAttacking = 0;
            game->enemies[i].attackTimer = 0;
            game->enemies[i].attackCooldown = 0;
            game->enemies[i].isHurt = 0;
            game->enemies[i].hurtTimer = 0;
            game->enemies[i].isDying = 0;
            game->enemies[i].deathTimer = 0;
        }
    }
    fclose(file);
    return 1;
}

void InitGame(GameState* game, SDL_Surface* playerSprite) {
    FreeGame(game);

    game->state = GAME;
    game->stageTime = 0;
    game->worldTime = 0;
    game->cameraX = 0;

    // Reset Gracza
    game->player.x = 100;
    game->player.y = 350;
    game->player.bmp = playerSprite;
    game->player.score = 0;
    game->player.isAttacking = 0;
    game->player.attackTimer = 0;
    game->player.direction = 1;
    game->player.maxHp = 100;
    game->player.hp = 100;
    game->player.hitCooldown = 0;
    game->player.isHurt = 0;
    game->player.hurtAnimTimer = 0;

    // Dash Reset
    game->player.lastKey = -1;
    game->player.lastKeyTime = -10.0;
    game->player.isDashing = 0;

    // Combo Reset
    game->player.comboHits = 0;
    game->player.comboMultiplier = 1;
    game->player.comboWindow = 0;

    for (int i = 0; i < 5; i++) {
        game->player.inputBuffer[i] = 0;
        game->player.inputTimes[i] = -10.0;
    }

    if (!LoadLevel(game, "config.txt")) {
        game->stageWidth = 2000;
        game->enemyCount = 1;
        game->enemies = (Enemy*)malloc(sizeof(Enemy));
        if (game->enemies) {
            game->enemies[0].x = 400; game->enemies[0].y = 350;
            game->enemies[0].active = 1; game->enemies[0].type = 0;
            game->enemies[0].w = 30; game->enemies[0].h = 60; game->enemies[0].hp = 50;
            game->enemies[0].stunTimer = 0;
            game->enemies[0].isAttacking = 0;
            game->enemies[0].attackTimer = 0;
            game->enemies[0].attackCooldown = 0;
            game->enemies[0].isHurt = 0; game->enemies[0].hurtTimer = 0;
            game->enemies[0].isDying = 0; game->enemies[0].deathTimer = 0;
        }
    }

    memset(game->playerName, 0, sizeof(game->playerName));
    game->nameLen = 0;
}

void SaveScore(const char* name, int score) {
    FILE* f = fopen("scores.txt", "a");
    if (f) {
        fprintf(f, "%s %d\n", name, score);
        fclose(f);
    }
}

int CompareScores(const void* a, const void* b) {
    HighScoreEntry* entryA = (HighScoreEntry*)a;
    HighScoreEntry* entryB = (HighScoreEntry*)b;
    return entryB->score - entryA->score;
}

void DrawHighScores(SDL_Surface* screen, SDL_Surface* charset) {
    FILE* f = fopen("scores.txt", "r");
    if (!f) {
        DrawString(screen, SCREEN_WIDTH / 2 - 40, 350, "Brak wynikow.", charset);
        return;
    }
    HighScoreEntry entries[50];
    int count = 0;
    while (count < 50 && fscanf(f, "%s %d", entries[count].name, &entries[count].score) == 2) {
        count++;
    }
    fclose(f);

    qsort(entries, count, sizeof(HighScoreEntry), CompareScores);

    DrawString(screen, SCREEN_WIDTH / 2 - 60, 330, "NAJLEPSZE WYNIKI:", charset);
    char buffer[128];
    int displayCount = (count < 5) ? count : 5;
    for (int i = 0; i < displayCount; i++) {
        sprintf(buffer, "%d. %s ... %d", i + 1, entries[i].name, entries[i].score);
        DrawString(screen, SCREEN_WIDTH / 2 - 80, 350 + (i * 15), buffer, charset);
    }
}

// --- MAIN ---
#ifdef __cplusplus
extern "C"
#endif
int main(int argc, char** argv) {
    int t1, t2, quit, rc;
    double delta;
    char text[128];
    SDL_Event event;
    SDL_Surface* screen, * charset;
    SDL_Texture* scrtex;
    SDL_Window* window;
    SDL_Renderer* renderer;

    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        printf("SDL_Init error: %s\n", SDL_GetError());
        return 1;
    }

    rc = SDL_CreateWindowAndRenderer(SCREEN_WIDTH, SCREEN_HEIGHT, 0, &window, &renderer);
    if (rc != 0) {
        SDL_Quit();
        printf("SDL_CreateWindow error: %s\n", SDL_GetError());
        return 1;
    };

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
    SDL_RenderSetLogicalSize(renderer, SCREEN_WIDTH, SCREEN_HEIGHT);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_SetWindowTitle(window, "Beat'em Up - Final Version");

    screen = SDL_CreateRGBSurface(0, SCREEN_WIDTH, SCREEN_HEIGHT, 32, 0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
    scrtex = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, SCREEN_WIDTH, SCREEN_HEIGHT);
    SDL_ShowCursor(SDL_DISABLE);

    // --- WCZYTYWANIE ZASOBÓW ---
    charset = SDL_LoadBMP("./cs8x8.bmp");
    if (!charset) { printf("Error: cs8x8.bmp missing\n"); return 1; };
    SDL_SetColorKey(charset, true, 0x000000);

    // 1. Kot (Gracz)
    SDL_Surface* playerWalk = SDL_LoadBMP("./cat.bmp");
    SDL_Surface* playerAttack = SDL_LoadBMP("./catAttackAnimation.bmp");
    SDL_Surface* playerHurt = SDL_LoadBMP("./catHurtAnimation.bmp");

    if (playerWalk) SDL_SetColorKey(playerWalk, true, 0x000000);
    else playerWalk = charset;

    if (playerAttack) SDL_SetColorKey(playerAttack, true, 0x000000);

    if (playerHurt) SDL_SetColorKey(playerHurt, true, 0x000000);

    // 2. Szkielet (Wróg)
    SDL_Surface* enemyWalk = SDL_LoadBMP("./mon.bmp");
    SDL_Surface* enemyAttack = SDL_LoadBMP("./monAttackAnimation.bmp");
    SDL_Surface* enemyHurt = SDL_LoadBMP("./monHurtAnimation.bmp");
    SDL_Surface* enemyDeath = SDL_LoadBMP("./monDeathAnimation.bmp");

    if (enemyWalk) SDL_SetColorKey(enemyWalk, true, 0x000000);
    else enemyWalk = charset;

    if (enemyAttack) SDL_SetColorKey(enemyAttack, true, 0x000000);

    if (enemyHurt) SDL_SetColorKey(enemyHurt, true, 0x000000);

    if (enemyDeath) SDL_SetColorKey(enemyDeath, true, 0x000000);


    // Kolory
    int czarny = SDL_MapRGB(screen->format, 0x00, 0x00, 0x00);
    int szary = SDL_MapRGB(screen->format, 0x40, 0x40, 0x40);
    int czerwonawy = SDL_MapRGB(screen->format, 0xFF, 0x33, 0x33);
    int niebieski = SDL_MapRGB(screen->format, 0x11, 0x11, 0xCC);
    int szary_ciemny = SDL_MapRGB(screen->format, 0x30, 0x30, 0x30);
    int niebieski_niebo = SDL_MapRGB(screen->format, 0x50, 0x80, 0xFF);

    // NOWE KOLORY DLA HUD
    int zolty = SDL_MapRGB(screen->format, 0xFF, 0xFF, 0x00);
    int bialy = SDL_MapRGB(screen->format, 0xFF, 0xFF, 0xFF);

    GameState game;
    memset(&game, 0, sizeof(GameState));
    game.enemies = NULL;
    game.state = MENU;

    // Zmienna trybu deweloperskiego
    int debugMode = 0;

    t1 = SDL_GetTicks();
    quit = 0;

    // Pętla główna
    while (!quit) {
        t2 = SDL_GetTicks();
        delta = (t2 - t1) * 0.001;
        t1 = t2;
        game.worldTime += delta;

        // --- UPDATE ---
        if (game.state == GAME) {
            game.stageTime += delta;
            if (game.player.hitCooldown > 0) game.player.hitCooldown -= delta;
            if (game.player.dashTimer > 0) game.player.dashTimer -= delta;
            else game.player.isDashing = 0;

            // Timer bólu gracza
            if (game.player.isHurt) {
                game.player.hurtAnimTimer -= delta;
                if (game.player.hurtAnimTimer <= 0) {
                    game.player.isHurt = 0;
                }
            }

            // Mnożnik
            if (game.player.comboWindow > 0) {
                game.player.comboWindow -= delta;
            }
            else {
                game.player.comboHits = 0;
                game.player.comboMultiplier = 1;
            }

            if (game.player.comboHits < 5) game.player.comboMultiplier = 1;
            else if (game.player.comboHits < 10) game.player.comboMultiplier = 2;
            else if (game.player.comboHits < 20) game.player.comboMultiplier = 3;
            else game.player.comboMultiplier = 5;

            // --- RUCH GRACZA ---
            // Gracz nie może się ruszać jak obrywa (lekki stun-lock)
            if (!game.player.isAttacking && !game.player.isHurt) {
                const Uint8* state = SDL_GetKeyboardState(NULL);
                double currentSpeed = (game.player.isDashing) ? PLAYER_DASH_SPEED : PLAYER_SPEED;

                if (state[SDL_SCANCODE_RIGHT]) { game.player.x += currentSpeed * delta; game.player.direction = 1; }
                if (state[SDL_SCANCODE_LEFT]) { game.player.x -= currentSpeed * delta; game.player.direction = -1; }
                if (state[SDL_SCANCODE_UP]) game.player.y -= currentSpeed * delta;
                if (state[SDL_SCANCODE_DOWN]) game.player.y += currentSpeed * delta;
            }

            if (game.player.x < 32) game.player.x = 32;
            if (game.player.x > game.stageWidth - 32) game.player.x = game.stageWidth - 32;
            if (game.player.y < FLOOR_Y) game.player.y = FLOOR_Y;
            if (game.player.y > SCREEN_HEIGHT - 32) game.player.y = SCREEN_HEIGHT - 32;

            game.cameraX = game.player.x - (SCREEN_WIDTH / 2);
            if (game.cameraX < 0) game.cameraX = 0;
            if (game.cameraX > game.stageWidth - SCREEN_WIDTH) game.cameraX = game.stageWidth - SCREEN_WIDTH;

            if (game.player.isAttacking) {
                game.player.attackTimer -= delta;
                if (game.player.attackTimer <= 0) game.player.isAttacking = 0;
            }

            // --- AI WROGÓW ---
            int activeEnemies = 0;
            for (int i = 0; i < game.enemyCount; i++) {
                // Obsługa umierania
                if (game.enemies[i].isDying) {
                    game.enemies[i].deathTimer -= delta;
                    if (game.enemies[i].deathTimer <= 0) {
                        game.enemies[i].isDying = 0;
                        game.enemies[i].active = 0; // Teraz definitywnie usuwamy
                    }
                    continue; // Jeśli umiera, nie robi nic innego
                }

                if (!game.enemies[i].active) continue;
                activeEnemies++;

                if (game.enemies[i].hurtTimer > 0) {
                    game.enemies[i].hurtTimer -= delta;
                    if (game.enemies[i].hurtTimer <= 0) game.enemies[i].isHurt = 0;
                }

                if (game.enemies[i].stunTimer > 0) game.enemies[i].stunTimer -= delta;
                if (game.enemies[i].attackCooldown > 0) game.enemies[i].attackCooldown -= delta;

                // AI działa tylko jak wróg nie obrywa i nie jest ogłuszony
                if (!game.enemies[i].isHurt && game.enemies[i].stunTimer <= 0) {

                    if (game.enemies[i].isAttacking) {
                        game.enemies[i].attackTimer -= delta;
                        if (game.enemies[i].attackTimer <= 0) {
                            game.enemies[i].isAttacking = 0;
                            game.enemies[i].attackCooldown = 2.0;
                        }
                    }
                    else {
                        double dx = game.player.x - game.enemies[i].x;
                        double dy = game.player.y - game.enemies[i].y;
                        double dist = sqrt(dx * dx + dy * dy);

                        if (dist < 50 && game.enemies[i].attackCooldown <= 0) {
                            game.enemies[i].isAttacking = 1;
                            game.enemies[i].attackTimer = 0.8;
                        }
                        else {
                            if (game.enemies[i].type == 0) {
                                if (dist > 40) {
                                    game.enemies[i].x += (dx / dist) * ENEMY_SPEED * delta;
                                    game.enemies[i].y += (dy / dist) * ENEMY_SPEED * delta;
                                }
                            }
                            else if (game.enemies[i].type == 1) {
                                if (fabs(dy) > 10) game.enemies[i].y += (dy > 0 ? 1 : -1) * ENEMY_SPEED * 0.8 * delta;
                                else {
                                    if (fabs(dx) > 250) game.enemies[i].x += (dx > 0 ? 1 : -1) * ENEMY_SPEED * 0.5 * delta;
                                    else if (fabs(dx) > 40) game.enemies[i].x += (dx > 0 ? 1 : -1) * (ENEMY_SPEED * 2.5) * delta;
                                }
                            }
                        }
                    }
                }

                // --- ATAK GRACZA VS WRÓG ---
                if (game.player.isAttacking) {
                    double range = (game.player.attackType == 2) ? 45.0 : 25.0;

                    if (game.player.attackType == 3) range = 55.0;

                    int damage = 10;
                    if (game.player.attackType == 2) damage = 25;
                    if (game.player.attackType == 3) damage = 40;

                    double attackX = game.player.x + (game.player.direction * range);

                    if (CheckCollision(attackX, game.player.y, range, 20, game.enemies[i].x, game.enemies[i].y, 30, 20)) {
                        // Można trafić tylko jeśli wróg nie jest już w stanie śmierci
                        if (game.enemies[i].stunTimer <= 0 && !game.enemies[i].isDying) {
                            game.enemies[i].hp -= damage;

                            // Efekt trafienia
                            game.enemies[i].stunTimer = (game.player.attackType == 2) ? 0.8 : 0.4;
                            game.enemies[i].isHurt = 1;
                            game.enemies[i].hurtTimer = 0.3; // Krótka animacja bólu
                            game.enemies[i].isAttacking = 0; // Przerwij atak wroga

                            game.player.comboHits++;
                            game.player.comboWindow = 2.0;
                            game.player.score += damage * game.player.comboMultiplier;

                            if (game.enemies[i].hp <= 0) {
                                // Rozpocznij procedurę śmierci
                                game.enemies[i].isDying = 1;
                                game.enemies[i].deathTimer = 0.8; // Czas trwania animacji śmierci
                                game.player.score += 100 * game.player.comboMultiplier;
                            }
                        }
                    }
                }

                // --- ATAK WROGA VS GRACZ ---
                if (game.enemies[i].active && game.enemies[i].isAttacking && !game.enemies[i].isHurt && !game.enemies[i].isDying && game.player.hitCooldown <= 0) {
                    // Moment zadania obrażeń (np. w połowie animacji)
                    if (game.enemies[i].attackTimer < 0.5 && game.enemies[i].attackTimer > 0.3) {
                        if (CheckCollision(game.player.x, game.player.y, 30, 20, game.enemies[i].x, game.enemies[i].y, 30, 20)) {
                            game.player.hp -= 10;
                            game.player.hitCooldown = 1.0;

                            // Animacja bólu gracza
                            game.player.isHurt = 1;
                            game.player.hurtAnimTimer = 0.4;
                            game.player.isAttacking = 0; // Przerwanie ataku

                            game.player.comboHits = 0;
                            game.player.comboMultiplier = 1;
                            game.player.comboWindow = 0;

                            if (game.player.hp <= 0) {
                                game.state = GAME_OVER;
                                memset(game.playerName, 0, 32); game.nameLen = 0;
                            }
                        }
                    }
                }
            }

            // Warunek zwycięstwa (wszyscy martwi i brak aktywnych animacji śmierci)
            int anyDying = 0;
            for (int i = 0; i < game.enemyCount; i++) if (game.enemies[i].isDying) anyDying = 1;

            if (activeEnemies == 0 && !anyDying && game.player.x > game.stageWidth - 100) {
                game.state = WIN;
                memset(game.playerName, 0, 32); game.nameLen = 0;
            }
        }

        // --- RYSOWANIE ---
        SDL_FillRect(screen, NULL, czarny);

        if (game.state == MENU) {
            DrawString(screen, SCREEN_WIDTH / 2 - 40, 100, "BEAT'EM UP PROJEKT", charset);
            DrawString(screen, SCREEN_WIDTH / 2 - 60, 140, "N - Nowa Gra", charset);
            DrawString(screen, SCREEN_WIDTH / 2 - 60, 160, "ESC - Wyjscie", charset);

            DrawString(screen, SCREEN_WIDTH / 2 - 60, 200, "STEROWANIE:", charset);
            DrawString(screen, SCREEN_WIDTH / 2 - 60, 220, "Strzalki - Ruch", charset);
            DrawString(screen, SCREEN_WIDTH / 2 - 60, 240, "2x Strzalka - DASH", charset);
            DrawString(screen, SCREEN_WIDTH / 2 - 60, 260, "Z - Szybki Atak / 3xZ - COMBO", charset);
            DrawString(screen, SCREEN_WIDTH / 2 - 60, 280, "X - Silny Atak", charset);
            DrawString(screen, SCREEN_WIDTH / 2 - 60, 300, "F1 - Tryb Deweloperski", charset);

            // --- WYMÓG 4: LISTA ZREALIZOWANYCH PUNKTÓW ---
            DrawString(screen, SCREEN_WIDTH / 2 - 80, 420, "Zrealizowano:", charset);
            DrawString(screen, SCREEN_WIDTH / 2 - 80, 435, "Podstawa + A, B, C, D, E, G, H", charset);

            DrawHighScores(screen, charset);
        }
        else if (game.state == GAME) {
            // TŁO
            DrawRectangle(screen, 0, 0, SCREEN_WIDTH, FLOOR_Y, niebieski_niebo, niebieski_niebo);
            DrawRectangle(screen, 0, FLOOR_Y, SCREEN_WIDTH, SCREEN_HEIGHT - FLOOR_Y, szary, szary);

            // Linie pomocnicze podłogi
            int gridSize = 100;
            int startGridX = ((int)game.cameraX / gridSize) * gridSize;
            for (int worldX = startGridX; worldX < startGridX + SCREEN_WIDTH + gridSize; worldX += gridSize) {
                int screenX = worldX - (int)game.cameraX;
                if (screenX >= 0 && screenX < SCREEN_WIDTH) {
                    DrawLine(screen, screenX, FLOOR_Y, SCREEN_HEIGHT - FLOOR_Y, 0, 1, szary_ciemny);
                }
            }

            // --- KOLOROWY HUD COMBO ---
            if (game.player.comboHits > 1) {
                char comboText[32];

                // Kolory zależne od combo
                Uint32 barColor = bialy;
                const char* praise = "GOOD!";
                if (game.player.comboHits >= 5) { barColor = zolty; praise = "GREAT!"; }
                if (game.player.comboHits >= 10) { barColor = czerwonawy; praise = "BRUTAL!"; }

                sprintf(comboText, "%d HITS - %s", game.player.comboHits, praise);
                DrawString(screen, SCREEN_WIDTH / 2 - 40, 50, comboText, charset);

                sprintf(comboText, "x%d DAMAGE", game.player.comboMultiplier);
                DrawString(screen, SCREEN_WIDTH / 2 - 25, 65, comboText, charset);

                int barWidth = (int)(game.player.comboWindow * 50.0);
                DrawRectangle(screen, SCREEN_WIDTH / 2 - 25, 75, barWidth, 6, czarny, barColor);
            }

            // --- RYSOWANIE WROGÓW ---
            for (int i = 0; i < game.enemyCount; i++) {
                if (game.enemies[i].active || game.enemies[i].isDying) {
                    int drawX = (int)(game.enemies[i].x - game.cameraX);
                    int drawY = (int)(game.enemies[i].y);
                    int enemyW = 64;
                    int enemyH = 64;

                    SDL_Surface* currentSprite = enemyWalk;
                    int currentFrame = 0;

                    if (game.enemies[i].isDying) {
                        currentSprite = (enemyDeath != NULL) ? enemyDeath : enemyWalk;
                        double maxTime = 0.8;
                        double progress = 1.0 - (game.enemies[i].deathTimer / maxTime);
                        int frames = 6;
                        currentFrame = (int)(progress * frames);
                        if (currentFrame >= frames) currentFrame = frames - 1;
                    }
                    else if (game.enemies[i].isHurt) {
                        currentSprite = (enemyHurt != NULL) ? enemyHurt : enemyWalk;
                        currentFrame = (int)(game.worldTime * 10) % 2;
                    }
                    else if (game.enemies[i].isAttacking) {
                        currentSprite = (enemyAttack != NULL) ? enemyAttack : enemyWalk;
                        double progress = 1.0 - (game.enemies[i].attackTimer / 0.8);
                        int frames = 4;
                        currentFrame = (int)(progress * frames);
                        if (currentFrame >= frames) currentFrame = frames - 1;
                    }
                    else {
                        currentSprite = enemyWalk;
                        currentFrame = (int)(game.worldTime * 10) % 4;
                    }

                    DrawAnim(screen, currentSprite, drawX, drawY, currentFrame, enemyW, enemyH);

                    if (!game.enemies[i].isDying)
                        DrawRectangle(screen, drawX - 15, drawY - 40, (int)(30.0 * game.enemies[i].hp / 50.0), 3, niebieski, niebieski);
                }
            }

            // --- RYSOWANIE GRACZA ---
            if (game.player.hitCooldown <= 0 || (int)(game.worldTime * 20) % 2 == 0) {
                int drawX = (int)(game.player.x - game.cameraX);
                // POPRAWKA: Usunieto "- 32", teraz postac bedzie stala nogami na ziemi
                int drawY = (int)(game.player.y);
                int frameW = 64;
                int frameH = 64;

                SDL_Surface* pSprite = playerWalk;
                int pFrame = 0;

                if (game.player.isHurt) {
                    pSprite = (playerHurt != NULL) ? playerHurt : playerWalk;
                    double progress = 1.0 - (game.player.hurtAnimTimer / 0.4);
                    pFrame = (int)(progress * 3);
                    if (pFrame > 2) pFrame = 2;
                }
                else if (game.player.isAttacking) {
                    pSprite = (playerAttack != NULL) ? playerAttack : playerWalk;
                    double maxTime = (game.player.attackType == 2) ? 0.6 : 0.2;
                    if (game.player.attackType == 3) maxTime = 0.5;

                    double progress = 1.0 - (game.player.attackTimer / maxTime);
                    int frames = 3;
                    pFrame = (int)(progress * frames);
                    if (pFrame >= frames) pFrame = frames - 1;
                }
                else {
                    const Uint8* state = SDL_GetKeyboardState(NULL);
                    if (state[SDL_SCANCODE_LEFT] || state[SDL_SCANCODE_RIGHT] ||
                        state[SDL_SCANCODE_UP] || state[SDL_SCANCODE_DOWN]) {
                        pFrame = (int)(game.worldTime * 15) % 4;
                    }
                }

                DrawAnim(screen, pSprite, drawX, drawY, pFrame, frameW, frameH);
                if (game.player.isDashing) DrawString(screen, drawX - 10, drawY - 40, "DASH!", charset);
            }

            sprintf(text, "SCORE: %d", game.player.score);
            DrawString(screen, 10, 10, text, charset);

            DrawString(screen, 10, 25, "HP:", charset);
            DrawRectangle(screen, 40, 25, (int)(100.0 * game.player.hp / 100.0), 8, czerwonawy, czerwonawy);

            sprintf(text, "TIME: %.1f", game.stageTime);
            DrawString(screen, 300, 10, text, charset);

            // Info o wymaganiach na dole ekranu
            DrawString(screen, 10, SCREEN_HEIGHT - 15, "Wymagania: A,B,C,D,E,G,H + Debug(F1)", charset);

            // --- TRYB DEWELOPERSKI (WYMÓG B.d) ---
            if (debugMode) {
                DrawString(screen, 10, 380, "--- DEBUG MODE ---", charset);
                char bufText[128];
                sprintf(bufText, "Buffer: [%d] [%d] [%d] [%d] [%d]",
                    game.player.inputBuffer[0], game.player.inputBuffer[1],
                    game.player.inputBuffer[2], game.player.inputBuffer[3],
                    game.player.inputBuffer[4]);
                DrawString(screen, 10, 395, bufText, charset);

                if (game.player.isAttacking) DrawString(screen, 10, 410, "State: ATTACK", charset);
                else if (game.player.isDashing) DrawString(screen, 10, 410, "State: DASH", charset);
                else DrawString(screen, 10, 410, "State: NORMAL", charset);
            }
        }
        else if (game.state == GAME_OVER || game.state == WIN) {
            DrawString(screen, SCREEN_WIDTH / 2 - 40, 150, (game.state == WIN) ? "WYGRANA!" : "PORAZKA", charset);
            sprintf(text, "Twoj wynik: %d", game.player.score);
            DrawString(screen, SCREEN_WIDTH / 2 - 60, 180, text, charset);
            DrawString(screen, SCREEN_WIDTH / 2 - 80, 220, "Wpisz imie: ", charset);
            DrawString(screen, SCREEN_WIDTH / 2 + 10, 220, game.playerName, charset);
        }

        SDL_UpdateTexture(scrtex, NULL, screen->pixels, screen->pitch);
        SDL_RenderCopy(renderer, scrtex, NULL, NULL);
        SDL_RenderPresent(renderer);

        // --- OBSŁUGA KLAWISZY ---
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) quit = 1;
            else if (event.type == SDL_KEYDOWN) {
                int key = event.key.keysym.sym;
                if (key == SDLK_ESCAPE) quit = 1;

                // Przełączanie trybu debugowania
                if (key == SDLK_F1) debugMode = !debugMode;

                if (game.state == MENU) {
                    if (key == SDLK_n) InitGame(&game, playerWalk);
                }
                else if (game.state == GAME) {
                    if (!game.player.isHurt) { // Nie można atakować/dashować jak się obrywa
                        if (key == SDLK_z) {
                            AddInput(&game.player, key, game.worldTime);
                            if (!game.player.isAttacking) {
                                if (CheckComboSequence(&game.player, game.worldTime)) {
                                    game.player.isAttacking = 1;
                                    game.player.attackTimer = 0.5;
                                    game.player.attackType = 3;
                                    game.player.inputBuffer[4] = 0;
                                }
                                else {
                                    game.player.isAttacking = 1;
                                    game.player.attackTimer = 0.2;
                                    game.player.attackType = 1;
                                }
                            }
                        }
                        if (key == SDLK_x && !game.player.isAttacking) {
                            AddInput(&game.player, key, game.worldTime);
                            game.player.isAttacking = 1; game.player.attackTimer = 0.6; game.player.attackType = 2;
                        }
                        if (key == SDLK_LEFT || key == SDLK_RIGHT) {
                            if (key == game.player.lastKey && (game.worldTime - game.player.lastKeyTime) < DASH_TIME_WINDOW) {
                                game.player.isDashing = 1; game.player.dashTimer = 0.5;
                            }
                            game.player.lastKey = key; game.player.lastKeyTime = game.worldTime;
                        }
                    }
                }
                else if (game.state == GAME_OVER || game.state == WIN) {
                    if (key == SDLK_RETURN) {
                        if (game.nameLen > 0) SaveScore(game.playerName, game.player.score);
                        game.state = MENU;
                    }
                    else if (key == SDLK_BACKSPACE && game.nameLen > 0) game.playerName[--game.nameLen] = '\0';
                    else if (((key >= SDLK_a && key <= SDLK_z) || (key >= SDLK_0 && key <= SDLK_9)) && game.nameLen < 30) {
                        game.playerName[game.nameLen++] = (char)key;
                    }
                }
            }
        }
    }

    // Sprzątanie
    FreeGame(&game);
    if (playerWalk && playerWalk != charset) SDL_FreeSurface(playerWalk);
    if (playerAttack && playerAttack != charset) SDL_FreeSurface(playerAttack);
    if (playerHurt && playerHurt != charset) SDL_FreeSurface(playerHurt);

    if (enemyWalk && enemyWalk != charset) SDL_FreeSurface(enemyWalk);
    if (enemyAttack && enemyAttack != charset) SDL_FreeSurface(enemyAttack);
    if (enemyHurt && enemyHurt != charset) SDL_FreeSurface(enemyHurt);
    if (enemyDeath && enemyDeath != charset) SDL_FreeSurface(enemyDeath);

    if (charset) SDL_FreeSurface(charset);
    SDL_FreeSurface(screen);
    SDL_DestroyTexture(scrtex);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}