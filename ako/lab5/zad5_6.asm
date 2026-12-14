; Zadanie 5.6 - MOVAPS a wyrownanie danych
; void dodawanie_SSE (float * a);
;
; WYJASNIENIE BLEDU:
; Po ALIGN 16 adresy (wzgledem poczatku sekcji danych) sa nastepujace:
;   tabl_A : +0   (podzielny przez 16)
;   tabl_B : +16  (podzielny przez 16)
;   liczba : +32  (1 bajt)
;   tabl_C : +33  (NIE jest podzielny przez 16!)
; MOVAPS (a = aligned) wymaga, zeby adres operandu w pamieci byl
; podzielny przez 16. Gdy tak nie jest, procesor zglasza wyjatek
; ogolnej ochrony (#GP) -> w VS2022 "Access violation" / blad wykonania.
; MOVUPS (u = unaligned) dziala z dowolnym adresem.
;
; SPOSOBY KOREKCJI (dowolny z nich):
;   1) zamienic movaps na movups (dla tabl_C albo wszystkich),
;   2) dodac ALIGN 16 przed tabl_C (zastosowane ponizej),
;   3) przeniesc "liczba db 1" na koniec sekcji danych.
;
; Wynik: 6.0 9.0 12.0 15.0

.686
.XMM
.model flat
public _dodawanie_SSE

.data
ALIGN 16
tabl_A  dd 1.0, 2.0, 3.0, 4.0
tabl_B  dd 2.0, 3.0, 4.0, 5.0
liczba  db 1                            ; ta dana psula wyrownanie tabl_C
ALIGN 16                                ; KOREKTA: wyrownanie tabl_C do 16
tabl_C  dd 3.0, 4.0, 5.0, 6.0

.code
_dodawanie_SSE PROC
        push    ebp
        mov     ebp, esp

        mov     eax, [ebp+8]            ; adres tablicy wynikowej
        movaps  xmm2, tabl_A
        movaps  xmm3, tabl_B
        movaps  xmm4, tabl_C            ; teraz adres podzielny przez 16 -> OK
        addps   xmm2, xmm3
        addps   xmm2, xmm4
        movups  [eax], xmm2             ; tablica z C nie musi byc wyrownana -> movups

        pop     ebp
        ret
_dodawanie_SSE ENDP

END
