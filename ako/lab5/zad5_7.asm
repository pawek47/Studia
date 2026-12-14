; Zadanie 5.7 - porownanie wydajnosci: AVX (wektorowo) vs bez wektoryzacji
; TRYB 64-BITOWY (x64)! Bez dyrektyw .686 / .model.
;
; Obie funkcje licza:  matX[k] = scalarA * matX[k] + matY[k]   (AXPY)
;
; extern "C" int FMA_AVX   (float * matX, float * matY, float scalarA, int count);
; extern "C" int FMA_skalar(float * matX, float * matY, float scalarA, int count);
;
; Konwencja Windows x64:  RCX = matX,  RDX = matY,  XMM2 = scalarA,  R9D = count
; Wynik (int) w EAX: 0 = OK, 1 = zla dlugosc.
;
; UWAGA do przykladu z instrukcji: tam licznik petli to count/32,
; a w kazdym obiegu przetwarzanych jest 8 liczb - wiec dla count = 128
; liczone sa tylko 32 elementy, a GFlops wychodzi zawyzone 4 razy.
; Tutaj petla wykonuje sie count/8 razy, czyli liczone sa wszystkie elementy.

.code

;----------------------------------------------------------
; Wersja wektorowa: 8 floatow naraz w rejestrach YMM (256 bitow),
; jeden rozkaz FMA = mnozenie + dodawanie.
; Tablice musza byc wyrownane do 32 bajtow (vmovaps).
FMA_AVX PROC
        test    r9d, 7                  ; count musi byc wielokrotnoscia 8
        jnz     blad
        mov     eax, r9d
        shr     eax, 3                  ; liczba obiegow = count / 8
        jz      ok

        vbroadcastss ymm2, xmm2         ; ymm2 = 8 x scalarA (AVX2)

petla_avx:
        vmovaps ymm0, ymmword PTR [rcx]             ; 8 elementow matX
        vfmadd213ps ymm0, ymm2, ymmword PTR [rdx]   ; ymm0 = ymm2*ymm0 + matY
        vmovaps ymmword PTR [rcx], ymm0             ; zapis do matX
        add     rcx, 32                 ; 8 * 4 bajty
        add     rdx, 32
        dec     eax
        jnz     petla_avx

        vzeroupper                      ; konieczne przed powrotem do kodu SSE
ok:
        xor     eax, eax
        ret
blad:
        mov     eax, 1
        ret
FMA_AVX ENDP

;----------------------------------------------------------
; Wersja bez wektoryzacji: jedna liczba na obieg (rozkazy skalarne SS).
FMA_skalar PROC
        mov     eax, r9d
        test    eax, eax
        jz      koniec_s

petla_s:
        movss   xmm0, dword PTR [rcx]   ; matX[k]
        mulss   xmm0, xmm2              ; * scalarA
        addss   xmm0, dword PTR [rdx]   ; + matY[k]
        movss   dword PTR [rcx], xmm0
        add     rcx, 4
        add     rdx, 4
        dec     eax
        jnz     petla_s

koniec_s:
        xor     eax, eax
        ret
FMA_skalar ENDP

END
