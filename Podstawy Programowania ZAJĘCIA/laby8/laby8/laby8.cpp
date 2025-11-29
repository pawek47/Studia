#include <iostream>
using namespace std;
int main()
{
	typedef struct cat_n {
		int health;
		int height;
	}cat;
	int size;
	std::cin >> size;
	int* tab = (int*)malloc(sizeof(int) * size);
	free(tab);
	int size1, size2;
	std::cin >> size1 >> size2;
	int** tab2d = (int**)malloc(sizeof(int*) * size1);
	for (int i = 0; i < size1; i++) {
		tab2d[i] = (int*)malloc(sizeof(int*) * size2);
	}
	for (int i = 0; i < size1; i++) {
		free(tab2d[i]);
	}
	free(tab2d);
	int cats_n;
	std::cin >> cats_n;
	cat* clowder = (cat*)malloc(sizeof(cat)* cats_n);
}