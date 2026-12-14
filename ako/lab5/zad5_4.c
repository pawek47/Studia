/* Zadanie 5.4 - program testowy (wspolpracuje z zad5_4.asm) */
#include <stdio.h>

void int2float(int* calkowite, float* zmienno_przec);
void int2float_FPU(int* calkowite, float* zmienno_przec);

int main()
{
    int a[2] = { -17, 24 };
    float r[4];   /* movups zapisuje od razu 128 bitow -> 4 elementy */
    float s[2];

    int2float(a, r);
    printf("\nKonwersja SSE = %f %f\n", r[0], r[1]);

    int2float_FPU(a, s);
    printf("Konwersja FPU = %f %f\n", s[0], s[1]);
    return 0;
}
