; Zadanie 5.3 - sumowanie z nasyceniem 16 liczb 8-bitowych ze znakiem
; void dodaj_nasycenie (char * a, char * b, char * wynik);
;
; PADDSB dodaje 16 par bajtow ze znakiem z NASYCENIEM:
; jesli wynik wychodzi poza zakres <-128, 127>, to wpisywana jest
; wartosc graniczna (-128 albo 127), a nie "przekrecona" wartosc.
;
; Oczekiwane wyniki i (pozorne) bledy:
;   -128 + (-3) = -131  -> -128  (nasycenie)
;   -127 + (-3) = -130  -> -128  (nasycenie)
;   -126 + (-3) = -129  -> -128  (nasycenie)
;   -125 + (-3) = -128  -> -128  (poprawnie)
;   -124 ... -121       -> -127 ... -124 (poprawnie)
;    120 ... 124 + 3    ->  123 ... 127  (poprawnie)
;    125 + 3 = 128      ->  127  (nasycenie)
;    126 + 3 = 129      ->  127  (nasycenie)
;    127 + 3 = 130      ->  127  (nasycenie)
; To nie sa bledy - tak dziala arytmetyka nasycenia (przydatna np.
; przy jasnosci pikseli / glosnosci dzwieku: zamiast "przekrecenia"
; z bialego na czarny wynik zatrzymuje sie na maksimum).
; Zwykle dodawanie (PADDB) dalo by np. 127 + 3 = -126.

.686
.XMM
.model flat
public _dodaj_nasycenie

.code
_dodaj_nasycenie PROC
        push    ebp
        mov     ebp, esp
        push    ebx
        push    esi
        push    edi

        mov     esi, [ebp+8]            ; adres liczby_A
        mov     edi, [ebp+12]           ; adres liczby_B
        mov     ebx, [ebp+16]           ; adres tablicy wynikowej

        movdqu  xmm5, xmmword PTR [esi] ; 16 bajtow z A (u = adres nie musi byc /16)
        movdqu  xmm6, xmmword PTR [edi] ; 16 bajtow z B
        paddsb  xmm5, xmm6              ; 16 sum z nasyceniem
        movdqu  xmmword PTR [ebx], xmm5 ; zapis wyniku

        pop     edi
        pop     esi
        pop     ebx
        pop     ebp
        ret
_dodaj_nasycenie ENDP

END
