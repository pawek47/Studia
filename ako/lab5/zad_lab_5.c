#include <stdio.h>

double srednia_wazona(const double tablica_dane[], const double tablica_wagi[], unsigned int n);

int main()
{
    double tab[5] = {5, 4, 8.5, 90.4, 12.3};
    unsigned int n = 5;
    double wagi[5] = {1.3333, 4, 1, 0.5, 2.66666};
    float w = srednia_harm(tab, wagi,  n);
    printf("Srednia harmoniczna = %f\n", w);
    return 0;
}
