; Zadanie 5.5 - ADDSUBPS (SSE3)
; void pm_jeden (float * tabl);
;
; ADDSUBPS xmm_a, xmm_b:
;   element 0: a0 - b0
;   element 1: a1 + b1
;   element 2: a2 - b2
;   element 3: a3 + b3
; czyli dla indeksow nieparzystych (1, 3) dodaje, dla parzystych (0, 2) odejmuje.
;
; Dla tablicy {27.5, 143.57, 2100.0, -3.51} wynik:
;             {26.5, 144.57, 2099.0, -2.51}

.686
.XMM
.model flat
public _pm_jeden

.data
jedynki dd 1.0, 1.0, 1.0, 1.0           ; cztery liczby 1.0 (float)

.code
_pm_jeden PROC
        push    ebp
        mov     ebp, esp
        push    esi

        mov     esi, [ebp+8]            ; adres tablicy

        movups  xmm5, [esi]             ; 4 floaty z tablicy
        movups  xmm6, jedynki           ; 4 x 1.0
        addsubps xmm5, xmm6             ; -1, +1, -1, +1
        movups  [esi], xmm5             ; zapis z powrotem do tablicy

        pop     esi
        pop     ebp
        ret
_pm_jeden ENDP

END
