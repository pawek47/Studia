#include <iostream>
#include <cmath> 

using namespace std;

struct Wierzcholek {
    double x; 
    double y;
};

int main() {
    int lines;
    if (!(cin >> lines)) return 0;

    for (int i = 0; i < lines; i++) {
        int n_wspolrzednych;
        cin >> n_wspolrzednych;

        int liczba_wierzcholkow = n_wspolrzednych / 2;
        Wierzcholek tab_w[1000];
        int suma = 0;

        for (int j = 0; j < liczba_wierzcholkow; j++) {
            cin >> tab_w[j].x >> tab_w[j].y;

            if (j != 0) {
                suma = suma + (tab_w[j - 1].x * tab_w[j].y - tab_w[j].x * tab_w[j - 1].y);
            }
        }

        if (liczba_wierzcholkow >= 3) {
            suma = suma + (tab_w[liczba_wierzcholkow - 1].x * tab_w[0].y - tab_w[0].x * tab_w[liczba_wierzcholkow - 1].y);
        }

        suma = abs(suma) / 2.0;

        cout << suma << "\n";
    }

    return 0;
}