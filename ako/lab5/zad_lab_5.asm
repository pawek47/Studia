.686
.model flat
public _srednia_harm

.code
_srednia_wazona PROC
        push    ebp
        mov     ebp, esp
        push    esi
        push    edi

        mov     esi, [ebp+8]            ; adres tablica_dane
        mov     edi, [ebp+12]           ; adres tablica_wagi
        mov     ecx, [ebp+16]           ; n

        fldz                            ; ST(0) = suma wag = 0
        fldz                            ; ST(0) = suma w*a = 0, ST(1) = suma wag
        jecxz   zero

petla:
        fld     qword PTR [edi]         ; ST(0) = w_i
        fadd    st(2), st(0)            ; suma wag += w_i
        fmul    qword PTR [esi]         ; ST(0) = w_i * a_i
        faddp   st(1), st(0)            ; suma w*a += w_i*a_i, pop
        add     esi, 8
        add     edi, 8
        loop    petla

        fxch                            ; ST(0) = suma wag, ST(1) = suma w*a
        fdivp   st(1), st(0)            ; ST(0) = suma w*a / suma wag
        jmp     koniec

zero:
        fstp    st(0)

koniec:
        pop     edi
        pop     esi
        pop     ebp
        ret
_srednia_wazona ENDP
END