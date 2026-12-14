/* Zadanie 5.1 - program testowy (wspolpracuje z zad5_1.asm) */
#include <stdio.h>

float srednia_harm(float* tablica, unsigned int n);

int main()
{
    float tab[3];
    unsigned int n = 3;

    printf("Podaj %u liczby: ", n);
    for (unsigned int i = 0; i < n; i++)
        scanf_s("%f", &tab[i]);

    float w = srednia_harm(tab, n);
    printf("Srednia harmoniczna = %f\n", w);
    /* np. dla 1 2 4 -> 3 / 1.75 = 1.714286 */
    return 0;
}
