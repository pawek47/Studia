#include <stdio.h>

extern __int64 suma_siedmiu_liczb(__int64 v1, __int64 v2, __int64
    v3, __int64 v4, __int64 v5, __int64 v6, __int64 v7);

int main()
{
	__int64 v1, v2, v3, v4, v5, v6, v7;
	printf("Podaj siedem liczb calkowitych: \n");
	scanf_s("%I64d %I64d %I64d %I64d %I64d %I64d %I64d", &v1, &v2, &v3, &v4, &v5, &v6, &v7);
	__int64 wynik = suma_siedmiu_liczb(v1, v2, v3, v4, v5, v6, v7);
    printf("\nsuma wynosi %I64d\n", wynik);
    return 0;
}