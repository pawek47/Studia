; Zadanie 5.2 - suma 20 poczatkowych wyrazow szeregu
;   1 + x/1 + x^2/(1*2) + x^3/(1*2*3) + ...
; float nowy_exp (float x);
;
; Kazdy wyraz liczony jest z poprzedniego:
;   wyraz_k = wyraz_(k-1) * x / k
; dzieki temu nie trzeba osobno liczyc potegi ani silni.
;
; Uklad stosu FPU w petli:
;   ST(0) = wyraz, ST(1) = suma, ST(2) = k

.686
.model flat
public _nowy_exp

.code
_nowy_exp PROC
        push    ebp
        mov     ebp, esp

        fld1                            ; ST(0) = k = 1
        fld1                            ; ST(0) = suma = 1 (wyraz zerowy), ST(1) = k
        fld1                            ; ST(0) = wyraz = 1, ST(1) = suma, ST(2) = k

        mov     ecx, 19                 ; 1 wyraz juz w sumie + 19 kolejnych = 20

petla:
        fmul    dword PTR [ebp+8]       ; wyraz = wyraz * x
        fdiv    st(0), st(2)            ; wyraz = wyraz / k
        fadd    st(1), st(0)            ; suma  = suma + wyraz
        fld1                            ; ST(0)=1, ST(1)=wyraz, ST(2)=suma, ST(3)=k
        faddp   st(3), st(0)            ; k = k + 1, pop
                                        ; ST(0)=wyraz, ST(1)=suma, ST(2)=k
        loop    petla

        fstp    st(0)                   ; usun wyraz -> ST(0)=suma, ST(1)=k
        fstp    st(1)                   ; suma -> ST(1), pop -> ST(0)=suma

        pop     ebp
        ret                             ; wynik w ST(0)
_nowy_exp ENDP

END
