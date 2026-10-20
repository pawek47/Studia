IMIE = "Pawel"
NAZWISKO = "Lipiak"
NR_INDEKSU = "208448"

import os
import random
import pygame

from swiat import Swiat
from gatunki import (
    Wilk, Owca, Lis, Zolw, Antylopa, Cyberowca, Czlowiek,
    Trawa, Mlecz, Guarana, WilczeJagody, BarszczSosnowskiego,
)

SZEROKOSC = 20
WYSOKOSC = 20
ROZMIAR_POLA = 28

PASEK_GORA = 36
PASEK_DOL = 130
PLIK_ZAPISU = "stan_swiata.txt"

SZER_OKNA = SZEROKOSC * ROZMIAR_POLA
WYS_OKNA = PASEK_GORA + WYSOKOSC * ROZMIAR_POLA + PASEK_DOL

KOLORY = {
    "Wilk": (85, 85, 85),
    "Owca": (220, 220, 220),
    "Lis": (224, 123, 57),
    "Zolw": (46, 125, 50),
    "Antylopa": (194, 160, 90),
    "Cyberowca": (0, 188, 212),
    "Czlowiek": (21, 101, 192),
    "Trawa": (124, 179, 66),
    "Mlecz": (253, 216, 53),
    "Guarana": (142, 36, 170),
    "WilczeJagody": (183, 28, 28),
    "BarszczSosnowskiego": (74, 20, 140),
}

BIALY = (255, 255, 255)
CZARNY = (0, 0, 0)
SZARY = (230, 230, 230)
TLO_PANELU = (245, 245, 245)

# Lista gatunków do dodawania myszką
GATUNKI_DO_DODANIA = [
    Wilk, Owca, Lis, Zolw, Antylopa, Cyberowca,
    Trawa, Mlecz, Guarana, WilczeJagody, BarszczSosnowskiego
]


def zaludnij_swiat(swiat):
    gatunki_startowe = [
        (Wilk, 3), (Owca, 3), (Lis, 3), (Zolw, 3), (Antylopa, 3),
        (Cyberowca, 2),
        (Trawa, 4), (Mlecz, 3), (Guarana, 2),
        (WilczeJagody, 2), (BarszczSosnowskiego, 2),
    ]
    for klasa, ile in gatunki_startowe:
        for _ in range(ile):
            org = klasa(swiat)
            org.wylosuj_wspolrzedne()
            swiat.dodaj_organizm(org)
    czlowiek = Czlowiek(swiat)
    czlowiek.wylosuj_wspolrzedne()
    swiat.dodaj_organizm(czlowiek)


def rysuj(ekran, swiat, font, font_maly, ostatnie_komunikaty, wybrany_gatunek_nazwa):
    ekran.fill(BIALY)

    napis = f"Autor: {IMIE} {NAZWISKO}   |   nr indeksu: {NR_INDEKSU}"
    ekran.blit(font.render(napis, True, CZARNY), (8, 8))

    offset_y = PASEK_GORA
    # siatka
    for i in range(SZEROKOSC + 1):
        x = i * ROZMIAR_POLA
        pygame.draw.line(ekran, SZARY, (x, offset_y),
                         (x, offset_y + WYSOKOSC * ROZMIAR_POLA))
    for j in range(WYSOKOSC + 1):
        y = offset_y + j * ROZMIAR_POLA
        pygame.draw.line(ekran, SZARY, (0, y), (SZER_OKNA, y))

    for org in swiat.organizmy:
        px = (org.get_x() - 1) * ROZMIAR_POLA
        py = offset_y + (org.get_y() - 1) * ROZMIAR_POLA
        kolor = KOLORY.get(org.nazwa_typu(), CZARNY)
        pygame.draw.rect(
            ekran, kolor,
            (px + 2, py + 2, ROZMIAR_POLA - 4, ROZMIAR_POLA - 4)
        )
        pygame.draw.rect(
            ekran, CZARNY,
            (px + 2, py + 2, ROZMIAR_POLA - 4, ROZMIAR_POLA - 4), 1
        )
        symbol = font_maly.render(org.rysowanie(), True, CZARNY)
        rect = symbol.get_rect(
            center=(px + ROZMIAR_POLA / 2, py + ROZMIAR_POLA / 2)
        )
        ekran.blit(symbol, rect)

    panel_y = PASEK_GORA + WYSOKOSC * ROZMIAR_POLA
    pygame.draw.rect(ekran, TLO_PANELU, (0, panel_y, SZER_OKNA, PASEK_DOL))
    podpowiedz = f"N - tura | strzalki - ruch | P - zapis | O - odczyt | Zmiana gatunku: SCROLL | Wybrano: {wybrany_gatunek_nazwa}"
    ekran.blit(font_maly.render(podpowiedz, True, CZARNY), (8, panel_y + 4))
    for i, tekst in enumerate(ostatnie_komunikaty[-6:]):
        ekran.blit(
            font_maly.render(tekst, True, CZARNY),
            (8, panel_y + 24 + i * 16)
        )

    pygame.display.flip()


def main():
    random.seed()
    pygame.init()
    ekran = pygame.display.set_mode((SZER_OKNA, WYS_OKNA))
    pygame.display.set_caption("Wirtualny Swiat - Programowanie Obiektowe")
    font = pygame.font.SysFont("Arial", 16, bold=True)
    font_maly = pygame.font.SysFont("Arial", 13)

    swiat = Swiat(SZEROKOSC, WYSOKOSC)
    zaludnij_swiat(swiat)
    komunikaty = []
    indeks_wybranego = 0

    dziala = True
    rysuj(ekran, swiat, font, font_maly, komunikaty, GATUNKI_DO_DODANIA[indeks_wybranego].__name__)
    while dziala:
        zdarzenie = pygame.event.wait()

        if zdarzenie.type == pygame.QUIT:
            dziala = False

        elif zdarzenie.type == pygame.KEYDOWN:
            czlowiek = swiat.znajdz_czlowieka()

            if zdarzenie.key == pygame.K_UP and czlowiek:
                czlowiek.kierunek = (0, -1)
            elif zdarzenie.key == pygame.K_DOWN and czlowiek:
                czlowiek.kierunek = (0, 1)
            elif zdarzenie.key == pygame.K_LEFT and czlowiek:
                czlowiek.kierunek = (-1, 0)
            elif zdarzenie.key == pygame.K_RIGHT and czlowiek:
                czlowiek.kierunek = (1, 0)

            elif zdarzenie.key == pygame.K_n:
                swiat.wykonaj_ture()
                komunikaty = list(swiat.komunikaty)

            elif zdarzenie.key == pygame.K_s and czlowiek:
                czlowiek.aktywuj_tarcze()
                komunikaty = list(swiat.komunikaty)

            elif zdarzenie.key == pygame.K_p:
                swiat.zapisz_do_pliku(PLIK_ZAPISU)
                komunikaty = [f"Zapisano stan do {PLIK_ZAPISU}"]

            elif zdarzenie.key == pygame.K_o:
                if os.path.exists(PLIK_ZAPISU):
                    swiat.wczytaj_z_pliku(PLIK_ZAPISU)
                    komunikaty = [f"Wczytano stan z {PLIK_ZAPISU}"]
                else:
                    komunikaty = [f"Brak pliku {PLIK_ZAPISU}"]

            # Awaryjnie można również zmieniać gatunki używając TAB
            elif zdarzenie.key == pygame.K_TAB:
                indeks_wybranego = (indeks_wybranego + 1) % len(GATUNKI_DO_DODANIA)

        elif zdarzenie.type == pygame.MOUSEBUTTONDOWN:
            if zdarzenie.button == 1:  # Lewy przycisk myszy
                mysz_x, mysz_y = zdarzenie.pos
                if PASEK_GORA <= mysz_y <= PASEK_GORA + WYSOKOSC * ROZMIAR_POLA:
                    grid_x = (mysz_x // ROZMIAR_POLA) + 1
                    grid_y = ((mysz_y - PASEK_GORA) // ROZMIAR_POLA) + 1

                    if swiat.czy_w_granicach(grid_x, grid_y) and swiat.plansza[grid_y][grid_x] is None:
                        klasa_gatunku = GATUNKI_DO_DODANIA[indeks_wybranego]
                        nowy_org = klasa_gatunku(swiat)
                        nowy_org.set_x(grid_x)
                        nowy_org.set_y(grid_y)
                        swiat.dodaj_organizm(nowy_org)
                        komunikaty = [f"Dodano {nowy_org.nazwa_typu()} na polu ({grid_x}, {grid_y})"]

            # Zmiana wybranego gatunku - Scroll lub prawy klik
            elif zdarzenie.button in (3, 4, 5):
                if zdarzenie.button == 4:  # Scroll w górę
                    indeks_wybranego = (indeks_wybranego + 1) % len(GATUNKI_DO_DODANIA)
                else:  # Scroll w dół lub Prawy klik (3)
                    indeks_wybranego = (indeks_wybranego - 1) % len(GATUNKI_DO_DODANIA)

        rysuj(ekran, swiat, font, font_maly, komunikaty, GATUNKI_DO_DODANIA[indeks_wybranego].__name__)

    pygame.quit()


if __name__ == "__main__":
    main()