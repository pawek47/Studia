/* Zadanie 5.3 - program testowy (wspolpracuje z zad5_3.asm) */
#include <stdio.h>

void dodaj_nasycenie(char* a, char* b, char* wynik);

int main()
{
    char liczby_A[16] = { -128, -127, -126, -125, -124, -123, -122,
                          -121, 120, 121, 122, 123, 124, 125, 126, 127 };
    char liczby_B[16] = { -3, -3, -3, -3, -3, -3, -3, -3,
                           3, 3, 3, 3, 3, 3, 3, 3 };
    char wynik[16];

    dodaj_nasycenie(liczby_A, liczby_B, wynik);

    for (int i = 0; i < 16; i++)
        printf("%5d + %3d = %5d\n", liczby_A[i], liczby_B[i], wynik[i]);
    return 0;
}
