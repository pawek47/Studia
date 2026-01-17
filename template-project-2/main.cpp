#define _USE_MATH_DEFINES
#include<math.h>
#include<stdio.h>
#include<string.h>

extern "C" {
#include"./SDL2-2.0.10/include/SDL.h"
#include"./SDL2-2.0.10/include/SDL_main.h"
}

#define SCREEN_WIDTH	640
#define SCREEN_HEIGHT	480

// --- STA£E GRY ---
#define PLAYER_SPEED    250.0 
#define ENEMY_SPEED     80.0  
#define STAGE_WIDTH     2000  
#define FLOOR_Y         230   
#define MAX_ENEMIES     10    

// --- FUNKCJE POMOCNICZE (BEZ ZMIAN) ---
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

// Rysowanie pojedynczego pixela (Wersja BEZPIECZNA)
void DrawPixel(SDL_Surface* surface, int x, int y, Uint32 color) {
    // ZABEZPIECZENIE: Jeœli pixel jest poza ekranem, nie rysuj go
    if (x < 0 || x >= surface->w || y < 0 || y >= surface->h) {
        return;
    }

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

// --- STRUKTURY GRY ---

struct Player {
    double x, y;
    SDL_Surface* bmp;
    int score;
    int isAttacking;
    double attackTimer;
    int direction;

    // NOWE: ¯ycie
    int hp;
    int maxHp;
    double hitCooldown; // Czas nietykalnoœci po oberwaniu
};

struct Enemy {
    double x, y;
    double w, h;
    int active;
    int type;
};

struct GameState {
    int state; // 0 = GRA, 1 = GAME OVER
    double worldTime;
    double stageTime;
    Player player;
    Enemy enemies[MAX_ENEMIES];
    double cameraX;
};

// Funkcja sprawdzaj¹ca kolizjê (Hitbox)
int CheckCollision(double x1, double y1, double w1, double h1,
    double x2, double y2, double w2, double h2) {
    if (x1 + w1 < x2) return 0;
    if (x1 > x2 + w2) return 0;
    if (y1 + h1 < y2) return 0;
    if (y1 > y2 + h2) return 0;
    return 1;
}

void InitGame(GameState* game, SDL_Surface* playerSprite) {
    game->state = 0; // Stan gry aktywny
    game->stageTime = 0;
    game->worldTime = 0;
    game->cameraX = 0;

    // Reset gracza
    game->player.x = 100;
    game->player.y = 400;
    game->player.bmp = playerSprite;
    game->player.score = 0;
    game->player.isAttacking = 0;
    game->player.attackTimer = 0;
    game->player.direction = 1;

    // NOWE: Inicjalizacja ¿ycia
    game->player.maxHp = 100;
    game->player.hp = 100;
    game->player.hitCooldown = 0;

    // Reset wrogów
    for (int i = 0; i < MAX_ENEMIES; i++) {
        game->enemies[i].active = 1;
        game->enemies[i].w = 40;
        game->enemies[i].h = 60;
        game->enemies[i].x = 600 + (i * 250); // Rozstawienie
        game->enemies[i].y = 360 + (i % 4) * 20;
        game->enemies[i].type = 0;
    }
}

// --- MAIN ---
#ifdef __cplusplus
extern "C"
#endif
int main(int argc, char** argv) {
    int t1, t2, quit, frames, rc;
    double delta, fpsTimer, fps;
    char text[128];

    SDL_Event event;
    SDL_Surface* screen, * charset;
    SDL_Surface* eti;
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
        printf("SDL_CreateWindowAndRenderer error: %s\n", SDL_GetError());
        return 1;
    };

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
    SDL_RenderSetLogicalSize(renderer, SCREEN_WIDTH, SCREEN_HEIGHT);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_SetWindowTitle(window, "Beat'em Up - HP System");

    screen = SDL_CreateRGBSurface(0, SCREEN_WIDTH, SCREEN_HEIGHT, 32,
        0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
    scrtex = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        SCREEN_WIDTH, SCREEN_HEIGHT);
    SDL_ShowCursor(SDL_DISABLE);

    // --- LOADING ---
    charset = SDL_LoadBMP("./cs8x8.bmp");
    if (charset == NULL) {
        printf("Error loading cs8x8.bmp\n");
        return 1;
    };
    SDL_SetColorKey(charset, true, 0x000000);

    eti = SDL_LoadBMP("./eti.bmp");
    if (eti == NULL) {
        printf("Error loading eti.bmp\n");
        return 1;
    };

    // Kolory
    int czarny = SDL_MapRGB(screen->format, 0x00, 0x00, 0x00);
    int szary = SDL_MapRGB(screen->format, 0x40, 0x40, 0x40);
    int czerwonawy = SDL_MapRGB(screen->format, 0xFF, 0x33, 0x33);
    int niebieski = SDL_MapRGB(screen->format, 0x11, 0x11, 0xCC);
    int zolty = SDL_MapRGB(screen->format, 0xFF, 0xFF, 0x00);
    int zielony = SDL_MapRGB(screen->format, 0x00, 0xFF, 0x00);
    int czerwony = SDL_MapRGB(screen->format, 0xFF, 0x00, 0x00);

    // --- START GRY ---
    GameState game;
    InitGame(&game, eti);

    t1 = SDL_GetTicks();
    frames = 0;
    fpsTimer = 0;
    fps = 0;
    quit = 0;

    while (!quit) {
        t2 = SDL_GetTicks();
        delta = (t2 - t1) * 0.001;
        t1 = t2;
        game.worldTime += delta;

        // --- LOGIKA TYLKO GDY GRA AKTYWNA ---
        if (game.state == 0) {
            game.stageTime += delta;

            // Zmniejszanie czasu nietykalnoœci
            if (game.player.hitCooldown > 0) game.player.hitCooldown -= delta;

            const Uint8* state = SDL_GetKeyboardState(NULL);

            // Ruch
            if (!game.player.isAttacking) {
                if (state[SDL_SCANCODE_RIGHT] || state[SDL_SCANCODE_D]) {
                    game.player.x += PLAYER_SPEED * delta;
                    game.player.direction = 1;
                }
                if (state[SDL_SCANCODE_LEFT] || state[SDL_SCANCODE_A]) {
                    game.player.x -= PLAYER_SPEED * delta;
                    game.player.direction = -1;
                }
                if (state[SDL_SCANCODE_UP] || state[SDL_SCANCODE_W]) game.player.y -= PLAYER_SPEED * delta;
                if (state[SDL_SCANCODE_DOWN] || state[SDL_SCANCODE_S]) game.player.y += PLAYER_SPEED * delta;
            }

            // Atak
            if (state[SDL_SCANCODE_SPACE] && !game.player.isAttacking) {
                game.player.isAttacking = 1;
                game.player.attackTimer = 0.25;
            }

            if (game.player.isAttacking) {
                game.player.attackTimer -= delta;
                if (game.player.attackTimer <= 0) game.player.isAttacking = 0;
            }

            // Ograniczenia
            if (game.player.x < 32) game.player.x = 32;
            if (game.player.x > STAGE_WIDTH - 32) game.player.x = STAGE_WIDTH - 32;
            if (game.player.y < FLOOR_Y) game.player.y = FLOOR_Y;
            if (game.player.y > SCREEN_HEIGHT - 32) game.player.y = SCREEN_HEIGHT - 32;

            // Kamera
            game.cameraX = game.player.x - (SCREEN_WIDTH / 2);
            if (game.cameraX < 0) game.cameraX = 0;
            if (game.cameraX > STAGE_WIDTH - SCREEN_WIDTH) game.cameraX = STAGE_WIDTH - SCREEN_WIDTH;

            // Logika Wrogów
            for (int i = 0; i < MAX_ENEMIES; i++) {
                if (game.enemies[i].active) {
                    // AI
                    if (game.enemies[i].x < game.player.x) game.enemies[i].x += ENEMY_SPEED * delta;
                    if (game.enemies[i].x > game.player.x) game.enemies[i].x -= ENEMY_SPEED * delta;

                    if (fabs(game.enemies[i].y - game.player.y) > 5) {
                        if (game.enemies[i].y < game.player.y) game.enemies[i].y += ENEMY_SPEED * delta;
                        if (game.enemies[i].y > game.player.y) game.enemies[i].y -= ENEMY_SPEED * delta;
                    }

                    // ATAK GRACZA NA WROGA
                    if (game.player.isAttacking) {
                        double attackX = game.player.x + (game.player.direction * 30);
                        if (CheckCollision(attackX - 25, game.player.y - 30, 50, 60,
                            game.enemies[i].x, game.enemies[i].y, game.enemies[i].w, game.enemies[i].h)) {
                            game.enemies[i].active = 0;
                            game.player.score += 100;
                        }
                    }

                    // NOWE: ATAK WROGA NA GRACZA (HP)
                    if (game.enemies[i].active && game.player.hitCooldown <= 0) {
                        if (CheckCollision(game.player.x - 20, game.player.y - 30, 40, 60,
                            game.enemies[i].x, game.enemies[i].y, game.enemies[i].w, game.enemies[i].h)) {

                            // Gracz traci ¿ycie
                            game.player.hp -= 20;
                            game.player.hitCooldown = 1.0; // 1 sekunda nietykalnoœci

                            // Odepchniêcie
                            if (game.player.x < game.enemies[i].x) game.player.x -= 30;
                            else game.player.x += 30;

                            // Sprawdzenie œmierci
                            if (game.player.hp <= 0) {
                                game.state = 1; // Prze³¹cz na Game Over
                            }
                        }
                    }
                }
            }
        } // Koniec bloku "if state == 0"

        // --- 2. RYSOWANIE ---
        SDL_FillRect(screen, NULL, czarny);

        // --- 2. RYSOWANIE ---
         // 1. Rysujemy "Niebo" (Górna czêœæ)
        SDL_FillRect(screen, NULL, czarny);

        // 2. Rysujemy "Pod³ogê" (Dolna czêœæ - szary prostok¹t)
        // Rysujemy du¿y szary prostok¹t od linii horyzontu (FLOOR_Y) do do³u ekranu
        DrawRectangle(screen, 0, FLOOR_Y, SCREEN_WIDTH, SCREEN_HEIGHT - FLOOR_Y, szary, szary);

        // Opcjonalnie: Linie siatki na pod³odze, ¿eby widzieæ ruch kamery
        for (int i = 0; i < STAGE_WIDTH; i += 100) {
            int lineX = i - (int)game.cameraX;
            if (lineX >= 0 && lineX < SCREEN_WIDTH)
                DrawLine(screen, lineX, FLOOR_Y, SCREEN_HEIGHT - FLOOR_Y, 0, 1, czarny);
        }

        // Rysowanie Wrogów
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (game.enemies[i].active) {
                DrawRectangle(screen,
                    (int)(game.enemies[i].x - game.cameraX),
                    (int)(game.enemies[i].y),
                    (int)game.enemies[i].w,
                    (int)game.enemies[i].h,
                    czerwonawy, czerwonawy);
            }
        }

        // Rysowanie Gracza (Miganie jeœli oberwa³)
        // Jeœli cooldown jest aktywny, rysujemy postaæ tylko w co drugiej klatce (miganie)
        if (game.player.hitCooldown <= 0 || (int)(game.player.hitCooldown * 20) % 2 == 0) {
            DrawSurface(screen, game.player.bmp,
                (int)(game.player.x - game.cameraX),
                (int)(game.player.y));
        }

        if (game.player.isAttacking) {
            int attackX = (int)(game.player.x + (game.player.direction * 30));
            DrawRectangle(screen, attackX - game.cameraX - 20, (int)game.player.y - 30, 40, 60, zolty, zolty);
        }

        // HUD - UI
        DrawRectangle(screen, 4, 4, SCREEN_WIDTH - 8, 50, niebieski, czarny);

        if (game.state == 0) {
            // Pasek ¿ycia (T³o czerwone, Wierzch zielony)
            DrawRectangle(screen, 10, 30, 100, 10, czerwony, czerwony); // T³o (uszkodzenia)
            if (game.player.hp > 0) {
                DrawRectangle(screen, 10, 30, game.player.hp, 10, zielony, zielony); // Aktualne HP
            }

            sprintf(text, "WYNIK: %d | HP: %d%%", game.player.score, game.player.hp);
            DrawString(screen, 10, 10, text, charset);
        }
        else if (game.state == 1) {
            // EKRAN GAME OVER
            sprintf(text, "GAME OVER! Koniec gry.");
            DrawString(screen, SCREEN_WIDTH / 2 - strlen(text) * 4, SCREEN_HEIGHT / 2 - 20, text, charset);

            sprintf(text, "Zdobyte punkty: %d", game.player.score);
            DrawString(screen, SCREEN_WIDTH / 2 - strlen(text) * 4, SCREEN_HEIGHT / 2, text, charset);

            sprintf(text, "Wcisnij 'N' aby zagrac od nowa");
            DrawString(screen, SCREEN_WIDTH / 2 - strlen(text) * 4, SCREEN_HEIGHT / 2 + 20, text, charset);
        }

        // --- KONIEC KLATKI ---
        fpsTimer += delta;
        if (fpsTimer > 0.5) {
            fps = frames * 2; frames = 0; fpsTimer -= 0.5;
        };
        frames++;

        SDL_UpdateTexture(scrtex, NULL, screen->pixels, screen->pitch);
        SDL_RenderCopy(renderer, scrtex, NULL, NULL);
        SDL_RenderPresent(renderer);

        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) quit = 1;
                if (event.key.keysym.sym == SDLK_n) InitGame(&game, eti); // Resetuje grê w ka¿dym momencie
                break;
            case SDL_QUIT:
                quit = 1;
                break;
            };
        };
    };

    SDL_FreeSurface(charset);
    SDL_FreeSurface(screen);
    SDL_FreeSurface(eti);
    SDL_DestroyTexture(scrtex);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
};