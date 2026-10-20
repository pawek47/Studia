#include <iostream>
#include <string>

using namespace std;

const int MAX_K = 20;

int stopienWierzcholka(int graf[MAX_K][MAX_K], int k, int w) {
    int stopien = 0;
    for (int j = 0; j < k; j++)
        stopien += graf[w][j];
    return stopien;
}

bool czyRegularny(int graf[MAX_K][MAX_K], int k, int d) {
    for (int w = 0; w < k; w++)
        if (stopienWierzcholka(graf, k, w) != d)
            return false;
    return true;
}

void wczytajGraf(int graf[MAX_K][MAX_K], int k) {
    int wartosc;
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            cin >> wartosc;
            if (i < MAX_K && j < MAX_K) graf[i][j] = wartosc;
        }
    }
}

void stworzCzworoscian(int g[MAX_K][MAX_K], int &k) {
    k = 4;
    for (int i = 0; i < k; i++)
        for (int j = 0; j < k; j++)
            g[i][j] = (i != j) ? 1 : 0;
}

void stworzOsmioscian(int g[MAX_K][MAX_K], int &k) {
    k = 6;
    int przeciwlegly[6] = {1, 0, 3, 2, 5, 4};
    for (int i = 0; i < k; i++)
        for (int j = 0; j < k; j++)
            g[i][j] = (i != j && przeciwlegly[i] != j) ? 1 : 0;
}

void stworzSzescian(int g[MAX_K][MAX_K], int &k) {
    k = 8;
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            if (i == j) { g[i][j] = 0; continue; }
            int roznica = i ^ j;
            g[i][j] = ((roznica & (roznica - 1)) == 0) ? 1 : 0;
        }
    }
}

void stworzDwudziestoscian(int g[MAX_K][MAX_K], int &k) {
    k = 12;
    for (int i = 0; i < k; i++)
        for (int j = 0; j < k; j++)
            g[i][j] = 0;

    auto dodajKrawedz = [&](int a, int b) { g[a][b] = g[b][a] = 1; };

    int biegunPolnocny = 0, biegunPoludniowy = 11;
    for (int i = 1; i <= 5; i++) dodajKrawedz(biegunPolnocny, i);
    for (int i = 6; i <= 10; i++) dodajKrawedz(biegunPoludniowy, i);
    for (int i = 0; i < 5; i++) dodajKrawedz(1 + i, 1 + (i + 1) % 5);
    for (int i = 0; i < 5; i++) dodajKrawedz(6 + i, 6 + (i + 1) % 5);
    for (int i = 0; i < 5; i++) {
        dodajKrawedz(1 + i, 6 + i);
        dodajKrawedz(1 + i, 6 + (i + 1) % 5);
    }
}

void stworzDwunastoscian(int g[MAX_K][MAX_K], int &k) {
    k = 20;
    for (int i = 0; i < k; i++)
        for (int j = 0; j < k; j++)
            g[i][j] = 0;

    auto dodajKrawedz = [&](int a, int b) { g[a][b] = g[b][a] = 1; };
    auto u = [](int i) { return i % 10; };
    auto v = [](int i) { return 10 + i % 10; };

    for (int i = 0; i < 10; i++) {
        dodajKrawedz(u(i), u(i + 1));
        dodajKrawedz(u(i), v(i));
        dodajKrawedz(v(i), v(i + 2));
    }
}

bool probujDopasowac(int wzor[MAX_K][MAX_K], int graf[MAX_K][MAX_K], int k,
                      int perm[MAX_K], bool uzyty[MAX_K], int i) {
    if (i == k) return true;

    for (int kandydat = 0; kandydat < k; kandydat++) {
        if (uzyty[kandydat]) continue;

        bool zgodne = true;
        for (int poprzedni = 0; poprzedni < i && zgodne; poprzedni++) {
            if (wzor[i][poprzedni] != graf[kandydat][perm[poprzedni]])
                zgodne = false;
        }

        if (zgodne) {
            perm[i] = kandydat;
            uzyty[kandydat] = true;
            if (probujDopasowac(wzor, graf, k, perm, uzyty, i + 1))
                return true;
            uzyty[kandydat] = false;
        }
    }
    return false;
}

bool czyIzomorficzne(int wzor[MAX_K][MAX_K], int graf[MAX_K][MAX_K], int k) {
    int perm[MAX_K];
    bool uzyty[MAX_K];
    for (int i = 0; i < k; i++) uzyty[i] = false;
    return probujDopasowac(wzor, graf, k, perm, uzyty, 0);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int wzorce[5][MAX_K][MAX_K];
    int wzorceK[5];
    int wzorceStopien[5];
    string wzorceNazwa[5];

    stworzCzworoscian(wzorce[0], wzorceK[0]);
    wzorceStopien[0] = 3;
    wzorceNazwa[0] = "czworoscian";

    stworzOsmioscian(wzorce[1], wzorceK[1]);
    wzorceStopien[1] = 4;
    wzorceNazwa[1] = "osmioscian";

    stworzSzescian(wzorce[2], wzorceK[2]);
    wzorceStopien[2] = 3;
    wzorceNazwa[2] = "szescian";

    stworzDwunastoscian(wzorce[3], wzorceK[3]);
    wzorceStopien[3] = 3;
    wzorceNazwa[3] = "dwunastoscian";

    stworzDwudziestoscian(wzorce[4], wzorceK[4]);
    wzorceStopien[4] = 5;
    wzorceNazwa[4] = "dwudziestoscian";

    int n;
    cin >> n;

    for (int t = 0; t < n; t++) {
        int k;
        cin >> k;
        int graf[MAX_K][MAX_K];
        wczytajGraf(graf, k);

        string wynik = "NIE";

        for (int b = 0; b < 5; b++) {
            if (wzorceK[b] != k) continue;
            if (!czyRegularny(graf, k, wzorceStopien[b])) continue;
            if (czyIzomorficzne(wzorce[b], graf, k)) {
                wynik = "TAK (" + wzorceNazwa[b] + ")";
                break;
            }
        }

        cout << wynik << "\n";
    }

    return 0;
}