
import random
from organizmy import Zwierze, Roslina


class Wilk(Zwierze):
    SYMBOL = "W"

    def __init__(self, swiat):
        super().__init__(swiat, sila=9, inicjatywa=5)

    def rysowanie(self):
        return self.SYMBOL


class Owca(Zwierze):
    SYMBOL = "O"

    def __init__(self, swiat):
        super().__init__(swiat, sila=4, inicjatywa=4)

    def rysowanie(self):
        return self.SYMBOL


class Lis(Zwierze):
    SYMBOL = "L"

    def __init__(self, swiat):
        super().__init__(swiat, sila=3, inicjatywa=7)

    def rysowanie(self):
        return self.SYMBOL

    def akcja(self):
        self._wiek += 1
        dx, dy = random.choice([(0, -1), (0, 1), (-1, 0), (1, 0)])
        nx, ny = self._x + dx, self._y + dy
        if not self._swiat.czy_w_granicach(nx, ny):
            return
        cel = self._swiat.plansza[ny][nx]
        if cel is not None and cel.get_sila() > self._sila:
            return
        self._sprobuj_ruszyc(nx, ny)


class Zolw(Zwierze):
    SYMBOL = "Z"

    def __init__(self, swiat):
        super().__init__(swiat, sila=2, inicjatywa=1)

    def rysowanie(self):
        return self.SYMBOL

    def akcja(self):
        self._wiek += 1
        if random.randint(0, 3) != 0:   # 75% szans na bezruch
            return
        dx, dy = random.choice([(0, -1), (0, 1), (-1, 0), (1, 0)])
        self._sprobuj_ruszyc(self._x + dx, self._y + dy)

    def czy_odbil_atak(self, atakujacy):
        return atakujacy.get_sila() < 5


class Antylopa(Zwierze):
    SYMBOL = "A"

    def __init__(self, swiat):
        super().__init__(swiat, sila=4, inicjatywa=4)

    def rysowanie(self):
        return self.SYMBOL

    def akcja(self):
        self._wiek += 1
        dx, dy = random.choice([(0, -1), (0, 1), (-1, 0), (1, 0)])
        krok = random.choice([1, 2])    # losowo o 1 lub 2 pola
        self._sprobuj_ruszyc(self._x + dx * krok, self._y + dy * krok)

    def kolizja(self, atakujacy):
        if type(self) is not type(atakujacy) and random.random() < 0.5:
            wolne = self._swiat.wolne_sasiednie_pola(self._x, self._y)
            if wolne:
                nx, ny = random.choice(wolne)
                self._swiat.plansza[self._y][self._x] = None
                self._x, self._y = nx, ny
                self._swiat.plansza[ny][nx] = self
                self._swiat.dodaj_komunikat("Antylopa uciekla przed walka")
                return
        super().kolizja(atakujacy)


class Cyberowca(Zwierze):
    SYMBOL = "Y"

    def __init__(self, swiat):
        super().__init__(swiat, sila=11, inicjatywa=4)

    def rysowanie(self):
        return self.SYMBOL

    def akcja(self):
        self._wiek += 1
        barszcz = self._znajdz_najblizszy_barszcz()
        if barszcz is None:
            # brak barszczu - rusza sie losowo jak owca
            dx, dy = random.choice([(0, -1), (0, 1), (-1, 0), (1, 0)])
            self._sprobuj_ruszyc(self._x + dx, self._y + dy)
            return
        dx = self._znak(barszcz.get_x() - self._x)
        dy = self._znak(barszcz.get_y() - self._y)
        if abs(barszcz.get_x() - self._x) >= abs(barszcz.get_y() - self._y):
            self._sprobuj_ruszyc(self._x + dx, self._y)
        else:
            self._sprobuj_ruszyc(self._x, self._y + dy)

    def _znajdz_najblizszy_barszcz(self):
        najblizszy = None
        najmniej = None
        for org in self._swiat.organizmy:
            if isinstance(org, BarszczSosnowskiego) and not org.czy_martwy:
                dystans = abs(org.get_x() - self._x) + abs(org.get_y() - self._y)
                if najmniej is None or dystans < najmniej:
                    najmniej = dystans
                    najblizszy = org
        return najblizszy

    @staticmethod
    def _znak(roznica):
        if roznica > 0:
            return 1
        if roznica < 0:
            return -1
        return 0


class Czlowiek(Zwierze):
    SYMBOL = "C"

    def __init__(self, swiat):
        super().__init__(swiat, sila=5, inicjatywa=4)
        self.kierunek = None
        self._tarcza_aktywna = False
        self._tury_tarczy = 0
        self._cooldown = 0

    def rysowanie(self):
        return self.SYMBOL

    def aktywuj_tarcze(self):
        if not self._tarcza_aktywna and self._cooldown == 0:
            self._tarcza_aktywna = True
            self._tury_tarczy = 5
            self._swiat.dodaj_komunikat("Tarcza Alzura aktywowana!")

    def aktualizuj_tarcze(self):
        if self._tarcza_aktywna:
            self._tury_tarczy -= 1
            if self._tury_tarczy <= 0:
                self._tarcza_aktywna = False
                self._cooldown = 5
                self._swiat.dodaj_komunikat("Tarcza Alzura wygasla")
        elif self._cooldown > 0:
            self._cooldown -= 1

    def tarcza_aktywna(self):
        return self._tarcza_aktywna

    def akcja(self):
        self._wiek += 1
        if self.kierunek is None:
            return
        dx, dy = self.kierunek
        self._sprobuj_ruszyc(self._x + dx, self._y + dy)

    def kolizja(self, atakujacy):
        if self._tarcza_aktywna:
            wolne = self._swiat.wolne_sasiednie_pola(
                atakujacy.get_x(), atakujacy.get_y()
            )
            if wolne:
                nx, ny = random.choice(wolne)
                self._swiat.plansza[atakujacy.get_y()][atakujacy.get_x()] = None
                atakujacy.set_x(nx)
                atakujacy.set_y(ny)
                self._swiat.plansza[ny][nx] = atakujacy
                self._swiat.dodaj_komunikat(
                    f"Tarcza Alzura odepchnela {atakujacy.nazwa_typu()}"
                )
            return
        if self._sila > atakujacy.get_sila():
            atakujacy.czy_martwy = True
            self._swiat.plansza[atakujacy.get_y()][atakujacy.get_x()] = None
            self._swiat.dodaj_komunikat(
                f"Czlowiek pokonal {atakujacy.nazwa_typu()}"
            )
        else:
            self._swiat.plansza[atakujacy.get_y()][atakujacy.get_x()] = None
            atakujacy.set_x(self._x)
            atakujacy.set_y(self._y)
            self._swiat.plansza[self._y][self._x] = atakujacy
            self.czy_martwy = True
            self._swiat.dodaj_komunikat(
                f"{atakujacy.nazwa_typu()} pokonal Czlowieka"
            )


class Trawa(Roslina):
    SYMBOL = "t"

    def __init__(self, swiat):
        super().__init__(swiat, sila=0)

    def rysowanie(self):
        return self.SYMBOL


class Mlecz(Roslina):
    SYMBOL = "m"

    def __init__(self, swiat):
        super().__init__(swiat, sila=0)

    def rysowanie(self):
        return self.SYMBOL

    def akcja(self):
        self._wiek += 1
        for _ in range(3):
            self._probuj_rozsiac()


class Guarana(Roslina):
    SYMBOL = "g"

    def __init__(self, swiat):
        super().__init__(swiat, sila=0)

    def rysowanie(self):
        return self.SYMBOL

    def kolizja(self, atakujacy):
        self._swiat.plansza[atakujacy.get_y()][atakujacy.get_x()] = None
        atakujacy.set_x(self._x)
        atakujacy.set_y(self._y)
        atakujacy.zwieksz_sile(3)
        self._swiat.plansza[self._y][self._x] = atakujacy
        self.czy_martwy = True
        self._swiat.dodaj_komunikat(
            f"{atakujacy.nazwa_typu()} zjadl guarane (+3 sily)"
        )


class WilczeJagody(Roslina):
    SYMBOL = "j"

    def __init__(self, swiat):
        super().__init__(swiat, sila=99)

    def rysowanie(self):
        return self.SYMBOL

    def kolizja(self, atakujacy):
        atakujacy.czy_martwy = True
        self.czy_martwy = True
        self._swiat.plansza[self._y][self._x] = None
        self._swiat.plansza[atakujacy.get_y()][atakujacy.get_x()] = None
        self._swiat.dodaj_komunikat(
            f"{atakujacy.nazwa_typu()} zjadl wilcze jagody i zginal"
        )


class BarszczSosnowskiego(Roslina):
    SYMBOL = "b"

    def __init__(self, swiat):
        super().__init__(swiat, sila=10)

    def rysowanie(self):
        return self.SYMBOL

    def akcja(self):
        self._wiek += 1
        for nx, ny in self._swiat.sasiednie_pola(self._x, self._y):
            cel = self._swiat.plansza[ny][nx]
            if (cel is not None and isinstance(cel, Zwierze)
                    and not isinstance(cel, Cyberowca)):
                cel.czy_martwy = True
                self._swiat.plansza[ny][nx] = None
                self._swiat.dodaj_komunikat(
                    f"Barszcz Sosnowskiego zabil {cel.nazwa_typu()}"
                )
        self._probuj_rozsiac()

    def kolizja(self, atakujacy):
        if isinstance(atakujacy, Cyberowca):
            self._swiat.plansza[atakujacy.get_y()][atakujacy.get_x()] = None
            atakujacy.set_x(self._x)
            atakujacy.set_y(self._y)
            self._swiat.plansza[self._y][self._x] = atakujacy
            self.czy_martwy = True
            self._swiat.dodaj_komunikat("Cyberowca zjadla barszcz Sosnowskiego")
            return
        atakujacy.czy_martwy = True
        self._swiat.plansza[atakujacy.get_y()][atakujacy.get_x()] = None
        self._swiat.dodaj_komunikat(
            f"{atakujacy.nazwa_typu()} zjadl barszcz Sosnowskiego i zginal"
        )


WSZYSTKIE_GATUNKI = {
    "Wilk": Wilk,
    "Owca": Owca,
    "Lis": Lis,
    "Zolw": Zolw,
    "Antylopa": Antylopa,
    "Cyberowca": Cyberowca,
    "Czlowiek": Czlowiek,
    "Trawa": Trawa,
    "Mlecz": Mlecz,
    "Guarana": Guarana,
    "WilczeJagody": WilczeJagody,
    "BarszczSosnowskiego": BarszczSosnowskiego,
}
