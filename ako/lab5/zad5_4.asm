; Zadanie 5.4 - zamiana dwoch liczb int na float
; void int2float (int * calkowite, float * zmienno_przec);
;
; Wersja 1 (wymagana): SSE, rozkaz CVTPI2PS
; Wersja 2 (dla porownania - "obie wersje" z tresci): koprocesor, FILD/FSTP
;
; UWAGA: MOVUPS zapisuje 128 bitow (4 floaty), wiec tablica wynikowa
; w C musi miec 4 elementy (float r[4]).

.686
.XMM
.model flat
public _int2float, _int2float_FPU

.code
;----------------------------------------------------------
_int2float PROC
        push    ebp
        mov     ebp, esp
        push    esi
        push    edi

        mov     esi, [ebp+8]            ; adres tablicy int
        mov     edi, [ebp+12]           ; adres tablicy float

        xorps   xmm5, xmm5              ; wyzerowanie (gorne 2 floaty = 0.0)
        cvtpi2ps xmm5, qword PTR [esi]  ; 2 x int (64 bity) -> 2 x float
                                        ; w mlodszych 64 bitach xmm5
        movups  [edi], xmm5             ; zapis 4 floatow (128 bitow)

        pop     edi
        pop     esi
        pop     ebp
        ret
_int2float ENDP

;----------------------------------------------------------
_int2float_FPU PROC
        push    ebp
        mov     ebp, esp
        push    esi
        push    edi

        mov     esi, [ebp+8]
        mov     edi, [ebp+12]

        fild    dword PTR [esi]         ; int -> ST(0)
        fstp    dword PTR [edi]         ; ST(0) -> float, pop
        fild    dword PTR [esi+4]
        fstp    dword PTR [edi+4]

        pop     edi
        pop     esi
        pop     ebp
        ret
_int2float_FPU ENDP

END
