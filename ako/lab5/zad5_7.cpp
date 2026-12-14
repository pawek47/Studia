/* Zadanie 5.7 - porownanie wydajnosci AVX vs bez wektoryzacji
   Projekt musi byc w trybie x64 (wspolpracuje z zad5_7.asm).
   Procesor musi obslugiwac AVX2 + FMA (Intel od Haswell, AMD od Zen).
*/
#include <stdio.h>
#include <Windows.h>

extern "C" int FMA_AVX(float* matX, float* matY, float scalar, int count);
extern "C" int FMA_skalar(float* matX, float* matY, float scalar, int count);

#define LOOP_COUNT   128          /* dlugosc wektora (wielokrotnosc 8) */
#define ITERS        10000000     /* liczba powtorzen (w instrukcji 1e8 - dluzej) */
#define FLOPSPERCALC 2            /* mnozenie + dodawanie */

__declspec(align(64)) float fa[LOOP_COUNT];
__declspec(align(64)) float fb[LOOP_COUNT];

void init()
{
    for (int i = 0; i < LOOP_COUNT; i++)
    {
        fa[i] = (float)i + 0.1f;
        fb[i] = (float)i + 0.2f;
    }
}

double teraz()
{
    LARGE_INTEGER f, t;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&t);
    return (double)t.QuadPart / (double)f.QuadPart;
}

double test(int (*funkcja)(float*, float*, float, int), const char* nazwa)
{
    /* a = 0.5 -> wartosci zbiegaja do 2*fb, nie ma przepelnienia (inf) */
    float a = 0.5f;
    init();

    double t0 = teraz();
    for (int j = 0; j < ITERS; j++)
        if (funkcja(fa, fb, a, LOOP_COUNT) != 0) { printf("Blad dlugosci\n"); return 0; }
    double t = teraz() - t0;

    double gflop = 1.0e-9 * LOOP_COUNT * (double)ITERS * FLOPSPERCALC;
    printf("%-12s czas = %8.3f s   wydajnosc = %8.3f GFLOPS   (fa[5] = %f)\n",
        nazwa, t, gflop / t, fa[5]);
    return t;
}

int main()
{
    printf("Wektor %d elementow, %d powtorzen\n\n", LOOP_COUNT, ITERS);

    double t_skalar = test(FMA_skalar, "bez AVX:");
    double t_avx    = test(FMA_AVX,    "AVX (FMA):");

    if (t_avx > 0.0)
        printf("\nPrzyspieszenie AVX = %.2f x\n", t_skalar / t_avx);
    return 0;
}
