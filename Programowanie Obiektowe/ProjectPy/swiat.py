from gatunki import WSZYSTKIE_GATUNKI, Czlowiek


class Swiat:
    def __init__(self, szerokosc=20, wysokosc=20):
        self._szerokosc = szerokosc
        self._wysokosc = wysokosc
        self.organizmy = []
        self.komunikaty = []
        self.plansza = [
            [None] * (szerokosc + 2) for _ in range(wysokosc + 2)
        ]

    def get_szerokosc(self):
        return self._szerokosc

    def get_wysokosc(self):
        return self._wysokosc

    def czy_w_granicach(self, x, y):
        return 1 <= x <= self._szerokosc and 1 <= y <= self._wysokosc

    def dodaj_organizm(self, org):
        self.organizmy.append(org)
        self.plansza[org.get_y()][org.get_x()] = org

    def dodaj_komunikat(self, tekst):
        self.komunikaty.append(tekst)

    def sasiednie_pola(self, x, y):
        wynik = []
        for dy in (-1, 0, 1):
            for dx in (-1, 0, 1):
                if dx == 0 and dy == 0:
                    continue
                nx, ny = x + dx, y + dy
                if self.czy_w_granicach(nx, ny):
                    wynik.append((nx, ny))
        return wynik

    def wolne_sasiednie_pola(self, x, y):
        return [
            (nx, ny) for (nx, ny) in self.sasiednie_pola(x, y)
            if self.plansza[ny][nx] is None
        ]

    def znajdz_czlowieka(self):
        for org in self.organizmy:
            if isinstance(org, Czlowiek):
                return org
        return None

    def wykonaj_ture(self):

        self.komunikaty.clear()

        czlowiek = self.znajdz_czlowieka()
        if czlowiek is not None:
            czlowiek.aktualizuj_tarcze()

        self.organizmy.sort(
            key=lambda o: (o.get_inicjatywa(), o.get_wiek()),
            reverse=True,
        )
        for org in list(self.organizmy):
            if not org.czy_martwy:
                org.akcja()

        self.organizmy = [o for o in self.organizmy if not o.czy_martwy]

    def zapisz_do_pliku(self, sciezka):
        with open(sciezka, "w", encoding="utf-8") as f:
            f.write(f"{self._szerokosc} {self._wysokosc}\n")
            for org in self.organizmy:
                f.write(
                    f"{org.nazwa_typu()} {org.get_x()} {org.get_y()} "
                    f"{org.get_sila()} {org.get_wiek()}\n"
                )

    def wczytaj_z_pliku(self, sciezka):
        with open(sciezka, "r", encoding="utf-8") as f:
            linie = f.read().splitlines()

        szer, wys = map(int, linie[0].split())
        self._szerokosc = szer
        self._wysokosc = wys
        self.organizmy = []
        self.komunikaty = []
        self.plansza = [[None] * (szer + 2) for _ in range(wys + 2)]

        for linia in linie[1:]:
            if not linia.strip():
                continue
            nazwa, x, y, sila, wiek = linia.split()
            klasa = WSZYSTKIE_GATUNKI[nazwa]
            org = klasa(self)
            org.set_x(int(x))
            org.set_y(int(y))
            org._sila = int(sila)
            org.set_wiek(int(wiek))
            self.organizmy.append(org)
            self.plansza[int(y)][int(x)] = org
