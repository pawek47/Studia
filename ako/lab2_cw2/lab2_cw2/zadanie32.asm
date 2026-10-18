.686
.model flat

extern _ExitProcess@4 : PROC
extern __write : PROC
extern __read : PROC
extern _MessageBoxW@16 : PROC

public _main

.data
; Tekst informacyjny dla konsoli
tekst_pocz  db 10, 'Prosze napisac jakis tekst '
            db 'i nacisnac Enter', 10
koniec_t    db ?

; Zmienne pomocnicze
liczba_znakow dd ?
magazyn       db 80 dup (?)     ; bufor na oryginalne znaki (1 bajt / znak)

; Zmienne dla MessageBoxW (Unicode - 2 bajty / znak)
magazynW      dw 80 dup (?)     ; bufor na przekonwertowane znaki
tytulW        dw 'W','y','n','i','k', 0 ; tytuł okienka zakończony zerem

.code
_main PROC
    ; 1. Wyświetlenie tekstu informacyjnego
    mov ecx, (OFFSET koniec_t) - (OFFSET tekst_pocz)
    push ecx
    push OFFSET tekst_pocz
    push 1 
    call __write
    add esp, 12

    ; 2. Czytanie wiersza z klawiatury
    push 80
    push OFFSET magazyn
    push 0
    call __read
    add esp, 12

    ; Zapisanie liczby wczytanych znaków
    mov liczba_znakow, eax

    ; 3. Przygotowanie pętli
    mov ecx, eax    ; licznik pętli (liczba znaków)
    mov ebx, 0      ; indeks dla tablicy 1-bajtowej (odczyt)
    mov edi, 0      ; indeks dla tablicy 2-bajtowej (zapis)

ptl:
    mov dl, magazyn[ebx] ; pobranie jednego znaku z konsoli
    mov ah, 0            ; zerowanie starszego bajtu rejestru AX
    mov al, dl           ; skopiowanie znaku do młodszego bajtu (AX ma teraz postać 16-bitową)

    ; --- SPRAWDZANIE POLSKICH LITER (CP852 -> UNICODE) ---
    cmp dl, 0A5H         ; ą
    jne sprawdz_c
    mov ax, 0104H        ; Ą
    jmp zapisz

sprawdz_c:
    cmp dl, 86H          ; ć
    jne sprawdz_e
    mov ax, 0106H        ; Ć
    jmp zapisz

sprawdz_e:
    cmp dl, 0A9H         ; ę
    jne sprawdz_l
    mov ax, 0118H        ; Ę
    jmp zapisz

sprawdz_l:
    cmp dl, 88H          ; ł
    jne sprawdz_n
    mov ax, 0141H        ; Ł
    jmp zapisz

sprawdz_n:
    cmp dl, 0E4H         ; ń
    jne sprawdz_o
    mov ax, 0143H        ; Ń
    jmp zapisz

sprawdz_o:
    cmp dl, 0A2H         ; ó
    jne sprawdz_s
    mov ax, 00D3H        ; Ó
    jmp zapisz

sprawdz_s:
    cmp dl, 98H          ; ś
    jne sprawdz_z_kreska
    mov ax, 015AH        ; Ś
    jmp zapisz

sprawdz_z_kreska:
    cmp dl, 0ABH         ; ź
    jne sprawdz_z_kropka
    mov ax, 0179H        ; Ź
    jmp zapisz

sprawdz_z_kropka:
    cmp dl, 0BEH         ; ż
    jne sprawdz_standard
    mov ax, 017BH        ; Ż
    jmp zapisz

    ; --- SPRAWDZANIE STANDARDOWYCH ZNAKÓW ASCII ---
sprawdz_standard:
    cmp dl, 'a'
    jb zapisz            ; skok, gdy znak mniejszy od 'a' (np. spacje, cyfry, Enter)
    cmp dl, 'z'
    ja zapisz            ; skok, gdy znak większy od 'z'
    sub al, 20H          ; zamiana standardowej małej litery na wielką

zapisz:
    ; 4. Zapis znaku do nowej tablicy i przesunięcie indeksów
    mov magazynW[edi], ax ; odesłanie 16-bitowego znaku do pamięci
    
    inc ebx               ; przesunięcie o 1 bajt w starej tablicy
    add edi, 2            ; przesunięcie o 2 bajty w nowej tablicy
    
    dec ecx               ; zmniejszenie licznika pętli
    jnz ptl               ; skok, dopóki licznik nie osiągnie zera

    ; 5. Dodanie zera na końcu 16-bitowego tekstu (zamiast byte ptr)
    mov ax, 0
    mov magazynW[edi], ax

    ; 6. Wyświetlenie komunikatu w MessageBoxW
    push 0                  ; styl przycisku (0 = MB_OK)
    push OFFSET tytulW      ; adres tytułu okna (Unicode)
    push OFFSET magazynW    ; adres przetworzonego tekstu (Unicode)
    push 0                  ; uchwyt okna nadrzędnego
    call _MessageBoxW@16    ; MessageBox sam czyści stos, nie dajemy "add esp, 16"

    ; 7. Zakończenie programu
    push 0
    call _ExitProcess@4 
_main ENDP
END