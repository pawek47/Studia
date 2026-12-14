/* Zadanie 5.2 - program testowy (wspolpracuje z zad5_2.asm) */
#include <stdio.h>
#include <math.h>

float nowy_exp(float x);

int main()
{
    float x;
    printf("Podaj x: ");
    scanf_s("%f", &x);

    printf("nowy_exp(%f) = %f\n", x, nowy_exp(x));
    printf("exp(%f)      = %f   (dla porownania)\n", x, exp(x));
    /* np. x = 1 -> 2.718282 */
    return 0;
}
