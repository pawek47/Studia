import random
from organizmy import Zwierze, Roslina




class Czlowiek(Zwierze):
    SYMBOL = "C"

    def __init__(self, swiat):
        super().__init__(swiat, sila=5, inicjatywa=4)
        self.kierunek = None
        self._tarcza_aktywna = False
        self._tury_tarczy = 0
        self._cooldown = 0

    def aktywuj_tarcze(self):
        if not self._tarcza_aktywna and self._cooldown == 0:
            self._tarcza_aktywna = True
            self._tury_tarczy = 5
            self._swiat.dodaj_komunikat("Czlowiek aktywowal Tarcze!")
        elif self._tarcza_aktywna:
            self._swiat.dodaj_komunikat("Tarcza dziala!")
        else:
            self._swiat.dodaj_komunikat(f"Cooldown tarczy: {self._cooldown}")

    def akcja(self):
        if self._tarcza_aktywna:
            self._tury_tarczy -= 1
            if self._tury_tarczy == 0: self._tarcza_aktywna = False; self._cooldown = 5
        elif self._cooldown > 0:
            self._cooldown -= 1

        self._wiek += 1
        if self.kierunek:
            self._sprobuj_ruszyc(self._x + self.kierunek[0], self._y + self.kierunek[1])
            self.kierunek = None

    def czy_odbil_atak(self, atakujacy):
        if self._tarcza_aktywna:
            self._swiat.dodaj_komunikat(f"Tarcza odbila {atakujacy.nazwa_typu()}!")
            return True
        return False