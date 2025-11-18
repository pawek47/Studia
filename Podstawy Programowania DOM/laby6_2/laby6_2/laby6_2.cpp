#include <iostream>
using namespace std;
#define SIZE 1000
int Rek(int tab[SIZE],int szukana, int index) {
	if (index < 0)
		return -1;
	if (tab[index] == szukana)
		return index;
	return Rek(tab, szukana, index - 1);
}
int main()
{
	int a;
	cin >> a;
	int tab[SIZE];
	for (int i = 0; i < a; i++) {
		cin >> tab[i];
	}
	int szukana;
	cin >> szukana;
	int wynik = Rek(tab, szukana, a - 1);
	cout << wynik;
}


