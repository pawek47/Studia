#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void scalaj(vector<long long>& T, int lewy_pocz, int lewy_koniec, int prawy_koniec) {
    vector<long long> L, P;

    for (int idx = lewy_pocz; idx <= lewy_koniec; idx++) {
        L.push_back(T[idx]);
    }

    for (int idx = lewy_koniec + 1; idx <= prawy_koniec; idx++) {
        P.push_back(T[idx]);
    }

    int i = 0, j = 0, k = lewy_pocz;

    while (i < (int)L.size() && j < (int)P.size()) {
        if (L[i] <= P[j]) {
            T[k] = L[i];
            i++;
        }
        else {
            T[k] = P[j];
            j++;
        }
        k++;
    }

    while (i < (int)L.size()) {
        T[k] = L[i];
        i++;
        k++;
    }

    while (j < (int)P.size()) {
        T[k] = P[j];
        j++;
        k++;
    }
}

void scalaj_sort(vector<long long>& T) {
    int n = T.size();
    int rozmiar = 1;

    while (rozmiar < n) {
        for (int i = 0; i < n - 1; i += 2 * rozmiar) {
            int lewy_pocz = i;
            int lewy_koniec = min(i + rozmiar - 1, n - 1);
            int prawy_koniec = min(i + 2 * rozmiar - 1, n - 1);

            if (lewy_koniec < prawy_koniec) {
                scalaj(T, lewy_pocz, lewy_koniec, prawy_koniec);
            }
        }
        rozmiar = 2 * rozmiar;
    }
}

int main() {
    int n;
    cin >> n;

    vector<long long> liczby(n);

    for (int i = 0; i < n; i++) {
        cin >> liczby[i];
    }

    scalaj_sort(liczby);

    for (int i = 0; i < n; i++) {
        cout << liczby[i] << "\n";
    }

    return 0;
}