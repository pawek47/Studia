#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define TRUE 1
#define FALSE 0

int red, green, blue, yellow;
unsigned long foreground, background;


//*************************************************************************************************************************
//funkcja przydzielania kolorow

int AllocNamedColor(char *name, Display* display, Colormap colormap)
{
  XColor col;
  XParseColor(display, colormap, name, &col);
  XAllocColor(display, colormap, name, &col);
  XAllocColor(display, colormap, &col);
  return col.pixel;
} 

//*************************************************************************************************************************
// inicjalizacja zmiennych globalnych okreslajacych kolory

int init_colors(Display* display, int screen_no, Colormap colormap)
{
  background = WhitePixel(display, screen_no);  //niech tlo bedzie biale
  foreground = BlackPixel(display, screen_no);  //niech ekran bedzie czarny
  red=AllocNamedColor("red", display, colormap);
  green=AllocNamedColor("green", display, colormap);
  blue=AllocNamedColor("blue", display, colormap);
  yellow=AllocNamedColor("yellow", display, colormap);
  return 0;
}

//*************************************************************************************************************************
// Glowna funkcja zawierajaca petle obslugujaca zdarzenia

int main(int argc, char *argv[])
{
  char            icon_name[] = "Grafika";
  char            title[]     = "Grafika komputerowa - Litera P (w/s lub strzalki, q = wyjscie)";
  Display*        display;    //gdzie bedziemy wysylac dane (do jakiego X servera)
  Window          window;     //nasze okno, gdzie bedziemy dokonywac roznych operacji
  GC              gc;         //tu znajduja sie informacje o parametrach graficznych
  XEvent          event;      //gdzie bedziemy zapisywac pojawiajace sie zdarzenia
  KeySym          key;        //informacja o stanie klawiatury 
  Colormap        colormap;
  int             screen_no;
  XSizeHints      info;       //informacje typu rozmiar i polozenie okna
  
  char            buffer[8];  //gdzie bedziemy zapamietywac znaki z klawiatury
  int             hm_keys;    //licznik klawiszy
  int             to_end;

  // =========================================================================
  // ZADANIE NA 5: Zmienne kontrolujace proporcje petelki litery P oraz limity
  // =========================================================================
  int wysokosc_petelki = 110; // poczatkowa wysokosc petelki w pikselach
  const int MIN_PETELKA = 60; // minimalna wysokosc (zeby otwor i skosy sie nie zdegenerowaly)
  const int MAX_PETELKA = 190;// maksymalna wysokosc (zeby zostal widoczny kawalek nogi litery P)
  const int KROK = 10;        // o ile pikseli zmieniamy rozmiar przy jednym nacisnieciu

  display    = XOpenDisplay("");                //otworz polaczenie z X serverem pobierz dane od zmiennej srodowiskowej DISPLAY ("")
  screen_no  = DefaultScreen(display);          //pobierz domyslny ekran dla tego wyswietlacza (0)
  colormap   = XDefaultColormap(display, screen_no);
  init_colors(display, screen_no, colormap);

  //okresl rozmiar i polozenie okna
  info.x = 100;
  info.y = 150;
  info.width = 500;
  info.height = 300;
  info.flags = PPosition | PSize;

  //majac wyswietlacz, stworz okno - domyslny uchwyt okna
  window = XCreateSimpleWindow(display, DefaultRootWindow(display), info.x, info.y, info.width, info.height, 7/* grubosc ramki */, foreground, background);
  XSetStandardProperties(display, window, title, icon_name, None, argv, argc, &info);
  //utworz kontekst graficzny do zarzadzania parametrami graficznymi (0,0) domyslne wartosci
  gc = XCreateGC(display, window, 0, 0);
  XSetBackground(display, gc, background);
  XSetForeground(display, gc, foreground);

  //okresl zdarzenia jakie nas interesuja, np. nacisniecie klawisza
  XSelectInput(display, window, (KeyPressMask | ExposureMask | ButtonPressMask| ButtonReleaseMask | Button1MotionMask));
  XMapRaised(display, window);  //wyswietl nasze okno na samym wierzchu wszystkich okien
      
  to_end = FALSE;

  while (to_end == FALSE)
  {
    XNextEvent(display, &event);  // czekaj na zdarzenia okreslone wczesniej przez funkcje XSelectInput

    switch(event.type)
    {
      case Expose:
        if (event.xexpose.count == 0)
        {
          // Wyczysc poprzednia zawartosc okna przed narysowaniem nowej klatki
          // (niezbedne przy skracaniu petelki i wymuszaniu Expose przez XSendEvent!)
          XClearWindow(display, window);

          // Ustawienie grubosci i stylu linii dla konturow
          XSetLineAttributes(display, gc, 3, LineSolid, CapRound, JoinMiter);

          // Obliczenie biezacych wspolrzednych pionowych na podstawie wysokosc_petelki
          int y_gora = 50;
          int y_dol_nogi = 250;
          int y_dol_petelki = y_gora + wysokosc_petelki;
          int skos = 25; // wysokosc gornego i dolnego skosu brzuszka

          // =========================================================================
          // ZADANIE NA 3: Litera P wypelniona jednym kolorem, z konturem w innym
          // =========================================================================
          XPoint punkty_P[] = {
            {150, y_gora},                 // lewy gorny rog
            {230, y_gora},                 // gora brzuszka
            {270, y_gora + skos},          // prawy gorny skos brzuszka
            {270, y_dol_petelki - skos},   // prawy bok brzuszka
            {230, y_dol_petelki},          // prawy dolny skos brzuszka
            {190, y_dol_petelki},          // dol brzuszka przy nodze
            {190, y_dol_nogi},             // prawy dolny rog nogi
            {150, y_dol_nogi},             // lewy dolny rog nogi
            {150, y_gora}                  // zamkniecie konturu
          };
          int liczba_punktow = sizeof(punkty_P) / sizeof(XPoint);

          // 1. Wypelnienie litery P (kolor niebieski)
          XSetForeground(display, gc, blue);
          XFillPolygon(display, window, gc, punkty_P, liczba_punktow - 1, Nonconvex, CoordModeOrigin);

          // 2. Narysowanie zewnetrznego konturu (kolor czerwony)
          XSetForeground(display, gc, red);
          XDrawLines(display, window, gc, punkty_P, liczba_punktow, CoordModeOrigin);


          // =========================================================================
          // ZADANIE NA 4: Dodanie 'otworu' (polkola/pol-elipsy) z uzyciem XFillArc()
          // =========================================================================
          int margines_otworu = 25; // grubosc gornej i dolnej scianki brzuszka
          int arc_x = 150;
          int arc_y = y_gora + margines_otworu;
          unsigned int arc_width = 80;
          // Wysokosc otworu rozciaga sie i skraca w pionie razem z petelka!
          unsigned int arc_height = wysokosc_petelki - 2 * margines_otworu;
          
          int angle1 = -90 * 64;
          int angle2 = 180 * 64;

          // 1. Wypelnienie polkola kolorem tla (wyciecie otworu)
          XSetForeground(display, gc, background);
          XFillArc(display, window, gc, arc_x, arc_y, arc_width, arc_height, angle1, angle2);

          // 2. Obrysowanie konturu wewnetrznego otworu
          XSetForeground(display, gc, red);
          XDrawArc(display, window, gc, arc_x, arc_y, arc_width, arc_height, angle1, angle2);
          XDrawLine(display, window, gc, arc_x + arc_width / 2, arc_y, arc_x + arc_width / 2, arc_y + arc_height);
        }
        break;

      case MappingNotify:
        XRefreshKeyboardMapping(&event.xmapping);
        break;

      case ButtonPress:
        if (event.xbutton.button == Button1)
        {
        }
        break;

      case KeyPress:
        hm_keys = XLookupString(&event.xkey, buffer, 8, &key, 0);
        {
          int zmieniono = FALSE;

          if (hm_keys == 1)
          {
            if (buffer[0] == 'q')
            {
              to_end = TRUE; // koniec programu
            }
            // Rozciaganie petelki w pionie (klawisz 'w' lub '+') z ograniczeniem MAX_PETELKA
            else if (buffer[0] == 'w' || buffer[0] == '+')
            {
              if (wysokosc_petelki + KROK <= MAX_PETELKA)
              {
                wysokosc_petelki += KROK;
                zmieniono = TRUE;
              }
            }
            // Skracanie petelki w pionie (klawisz 's' lub '-') z ograniczeniem MIN_PETELKA
            else if (buffer[0] == 's' || buffer[0] == '-')
            {
              if (wysokosc_petelki - KROK >= MIN_PETELKA)
              {
                wysokosc_petelki -= KROK;
                zmieniono = TRUE;
              }
            }
          }
          // Dodatkowa obsluga strzalek gora/dol (dla strzalek hm_keys == 0, sprawdzamy KeySym)
          else
          {
            if (key == XK_Up && wysokosc_petelki + KROK <= MAX_PETELKA)
            {
              wysokosc_petelki += KROK;
              zmieniono = TRUE;
            }
            else if (key == XK_Down && wysokosc_petelki - KROK >= MIN_PETELKA)
            {
              wysokosc_petelki -= KROK;
              zmieniono = TRUE;
            }
          }

          // Wymuszenie przerysowania okienka (zgodnie z instrukcja do zadania na 5)
          if (zmieniono == TRUE)
          {
            event.type = Expose;
            event.xexpose.count = 0;
            XSendEvent(display, window, 0, ExposureMask, &event);
          }
        }
        break;

      default:
        break;
    }
  }

  XFreeGC(display, gc);
  XDestroyWindow(display, window);
  XCloseDisplay(display);

  return 0;
}