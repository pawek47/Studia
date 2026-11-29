from abc import ABC, abstractmethod
import random

class Organizm(ABC):

    def __init__(self, swiat, sila, inicjatywa):
        self._sila = sila
        self._inicjatywa = inicjatywa
        self._x = 0
        self._y = 0
        self._wiek = 0
        self._swiat = swiat
        self.czy_martwy = False

    @abstractmethod
    def akcja(self):
         pass
    @abstractmethod
    def rysowanie(self):
        pass
    @abstractmethod
    def kolizja(self, atakujacy):
        pass
    def czy_odbil_atak(self, atakujacy):
        return False

    def get_sila(self):
        return self._sila

    def zwieksz_sile(self, ile):
        self._sila += ile

    def get_inicjatywa(self):
        return self._inicjatywa

    def get_x(self):
        return self._x

    def get_y(self):
        return self._y

    def set_x(self, x):
        self._x = x

    def set_y(self, y):
        self._y = y

    def get_wiek(self):
        return self._wiek

    def set_wiek(self, wiek):
        self._wiek = wiek

    def wylosuj_wspolrzedne(self):
        while True:
            x = random.randint(1, self._swiat.get_szerokosc())
            y = random.randint(1, self._swiat.get_wysokosc())
            if self._swiat.plansza[y][x] is None:
                break
        self._x = x
        self._y = y

    def nazwa_typu(self):
        return type(self).__name__


class Roslina(Organizm):

    def __init__(self, swiat, sila):
        super().__init__(swiat, sila, inicjatywa=0)

    def akcja(self):
        self._wiek += 1
        self._probuj_rozsiac()

    def _probuj_rozsiac(self):
        if random.randint(0, 19) != 0:
            return
        nx = self._x + random.choice([-1, 0, 1])
        ny = self._y + random.choice([-1, 0, 1])
        if not self._swiat.czy_w_granicach(nx, ny):
            return
        if self._swiat.plansza[ny][nx] is not None:
            return
        nowa = type(self)(self._swiat)
        nowa.set_x(nx)
        nowa.set_y(ny)
        self._swiat.dodaj_organizm(nowa)
        self._swiat.dodaj_komunikat(
            f"{self.nazwa_typu()} rozsiala sie na ({nx},{ny})"
        )

    def kolizja(self, atakujacy):
        self._swiat.plansza[atakujacy.get_y()][atakujacy.get_x()] = None
        atakujacy.set_x(self._x)
        atakujacy.set_y(self._y)
        self._swiat.plansza[self._y][self._x] = atakujacy
        self.czy_martwy = True
        self._swiat.dodaj_komunikat(
            f"{atakujacy.nazwa_typu()} zjadl roslinę {self.nazwa_typu()}"
        )


class Zwierze(Organizm):

    def __init__(self, swiat, sila, inicjatywa):
        super().__init__(swiat, sila, inicjatywa)

    def akcja(self):
        self._wiek += 1
        dx, dy = random.choice([(0, -1), (0, 1), (-1, 0), (1, 0)])
        self._sprobuj_ruszyc(self._x + dx, self._y + dy)

    def _sprobuj_ruszyc(self, nx, ny):
        if not self._swiat.czy_w_granicach(nx, ny):
            return
        cel = self._swiat.plansza[ny][nx]
        if cel is not None:
            if cel.czy_odbil_atak(self):
                return
            cel.kolizja(self)
        else:
            self._swiat.plansza[ny][nx] = self
            self._swiat.plansza[self._y][self._x] = None
            self._x = nx
            self._y = ny

    def kolizja(self, atakujacy):
        if type(self) is type(atakujacy):
            # Ograniczenie rozmnażania do osobników dorosłych (wiek > 3)
            if self.get_wiek() > 3 and atakujacy.get_wiek() > 3:
                self._rozmnoz(atakujacy)
                # Wyzerowanie wieku po rozmnożeniu zapobiega spamowaniu dziećmi w każdej turze
                self.set_wiek(0)
                atakujacy.set_wiek(0)
            return

        if self._sila > atakujacy.get_sila():
            atakujacy.czy_martwy = True
            self._swiat.plansza[atakujacy.get_y()][atakujacy.get_x()] = None
            self._swiat.dodaj_komunikat(
                f"{self.nazwa_typu()} pokonal {atakujacy.nazwa_typu()}"
            )
        else:
            self._swiat.plansza[atakujacy.get_y()][atakujacy.get_x()] = None
            atakujacy.set_x(self._x)
            atakujacy.set_y(self._y)
            self._swiat.plansza[self._y][self._x] = atakujacy
            self.czy_martwy = True
            self._swiat.dodaj_komunikat(
                f"{atakujacy.nazwa_typu()} pokonal {self.nazwa_typu()}"
            )

    def _rozmnoz(self, partner):
        wolne = self._swiat.wolne_sasiednie_pola(self._x, self._y)
        if not wolne:
            return
        nx, ny = random.choice(wolne)
        mlode = type(self)(self._swiat)
        mlode.set_x(nx)
        mlode.set_y(ny)
        self._swiat.dodaj_organizm(mlode)
        self._swiat.dodaj_komunikat(f"{self.nazwa_typu()} rozmnozyl sie")