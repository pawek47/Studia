; Zadanie 5.1 - srednia harmoniczna
; float srednia_harm (float * tablica, unsigned int n);
;
;            n
; H = -----------------------
;     1/a1 + 1/a2 + ... + 1/an
;
; Wynik zwracany w ST(0) (konwencja C dla float/double).

.686
.model flat
public _srednia_harm

.code
_srednia_harm PROC
        push    ebp
        mov     ebp, esp
        push    esi

        mov     esi, [ebp+8]            ; adres tablicy
        mov     ecx, [ebp+12]           ; n

        fldz                            ; ST(0) = suma = 0
        jecxz   koniec                  ; n = 0 -> zwracamy 0

petla:
        fld1                            ; ST(0) = 1,        ST(1) = suma
        fdiv    dword PTR [esi]         ; ST(0) = 1/a_i,    ST(1) = suma
        faddp   st(1), st(0)            ; ST(0) = suma + 1/a_i
        add     esi, 4                  ; nastepny float (4 bajty)
        loop    petla

        fild    dword PTR [ebp+12]      ; ST(0) = n,        ST(1) = suma
        fxch                            ; ST(0) = suma,     ST(1) = n
        fdivp   st(1), st(0)            ; ST(1) = n / suma, pop
                                        ; ST(0) = wynik

koniec:
        pop     esi
        pop     ebp
        ret                             ; wynik w ST(0), reszta stosu FPU pusta
_srednia_harm ENDP

END
