#include <stdio.h>
void plus_jeden(int* a);
void liczba_przeciwna(int* a);
int main()
{
	int m, n;
	m = -5;
	n = m;
	plus_jeden(&m);
	printf("\n m = %d\n", m);
	liczba_przeciwna(&n);
	printf("\n n = %d\n", n);
	return 0;
}