.686
.model flat
extern __write : PROC
extern __read : PROC
extern _ExitProcess@4 : PROC
public _main
.data
    znaki db 12 dup (?)
    obszar db 12 dup (?)
    dziesiec dd 10
    dekoder db '0123456789ABCDEF'
.code
wczytaj_do_EAX_hex PROC
    ; zapisanie rejestrów roboczych (bez EAX, bo w nim zwracamy wynik!)
    push ebx
    push ecx
    push edx
    push esi
    push edi
    push ebp

    sub esp, 12                  ; rezerwacja 12 bajtów na stosie na znaki
    mov esi, esp                 ; ESI wskazuje na zarezerwowany bufor

    ; wczytanie tekstu z klawiatury
    push dword PTR 10            ; max iloœæ znaków
    push esi                     ; adres obszaru na stosie
    push dword PTR 0             ; numer urz¹dzenia (0 = klawiatura)
    call __read
    add esp, 12                  ; usuniêcie 3 argumentów ze stosu

    mov eax, 0                   ; tutaj bêdziemy sk³adaæ wynik

pocz_konw:
    mov dl, [esi]                ; pobranie kolejnego znaku ze stosu
    inc esi                      ; przesuniêcie wskaŸnika na nastêpny znak
    cmp dl, 10                   ; czy naciœniêto Enter?
    je gotowe                    ; jeœli tak, koñczymy

    ; sprawdzenie czy znak to '0'..'9'
    cmp dl, '0'
    jb pocz_konw                 ; inny znak -> ignoruj
    cmp dl, '9'
    ja sprawdzaj_dalej
    sub dl, '0'                  ; zamiana ASCII na liczbê 0..9

dopisz:
    shl eax, 4                   ; przesuniêcie EAX o 4 bity w lewo
    or al, dl                    ; dopisanie 4-bitowej cyfry na koniec EAX
    jmp pocz_konw

sprawdzaj_dalej:
    ; sprawdzenie czy znak to 'A'..'F'
    cmp dl, 'A'
    jb pocz_konw
    cmp dl, 'F'
    ja sprawdzaj_dalej2
    sub dl, 'A' - 10             ; zamiana ASCII na liczbê 10..15
    jmp dopisz

sprawdzaj_dalej2:
    ; sprawdzenie czy znak to 'a'..'f'
    cmp dl, 'a'
    jb pocz_konw
    cmp dl, 'f'
    ja pocz_konw
    sub dl, 'a' - 10             ; zamiana ASCII na liczbê 10..15
    jmp dopisz

gotowe:
    add esp, 12                  ; zwolnienie 12 bajtów bufora ze stosu
    pop ebp
    pop edi
    pop esi
    pop edx
    pop ecx
    pop ebx
    ret
wczytaj_do_EAX_hex ENDP

wyswietl_EAX PROC
    pusha                   ; zapisujemy wszystkie rejestry na stosie

    mov esi, 10             ; indeks w tablicy 'znaki' (zaczynamy od koñca)
    mov ebx, 10             ; dzielnik równy 10

konwersja:
    mov edx, 0              ; zerowanie starszej czêœci dzielnej (EDX:EAX)
    div ebx                 ; dzielenie przez 10: iloraz w EAX, reszta w EDX (DL)
    add dl, 30H             ; zamiana cyfry 0-9 na znak ASCII '0'-'9'
    mov znaki[esi], dl      ; wpisanie znaku do tablicy w pamiêci
    dec esi                 ; przesuniêcie indeksu w lewo
    cmp eax, 0              ; czy iloraz spad³ ju¿ do zera?
    jne konwersja           ; jeœli nie, dzielimy dalej

wypeln:
    or esi, esi             ; sprawdzamy, czy ESI == 0
    jz wyswietl             ; jeœli tak, koñczymy wype³nianie spacjami
    mov byte PTR znaki[esi], 20H ; wpisujemy spacjê (20H) w puste miejsca z lewej
    dec esi
    jmp wypeln

wyswietl:
    mov byte PTR znaki[0], 0AH   ; znak nowej linii na pocz¹tku
    mov byte PTR znaki[11], 0AH  ; znak nowej linii na koñcu

    ; wyœwietlenie przygotowanej tablicy na ekranie
    push dword PTR 12            ; liczba znaków do wyœwietlenia
    push dword PTR OFFSET znaki  ; adres tablicy 'znaki'
    push dword PTR 1             ; numer urz¹dzenia (1 = ekran)
    call __write                 ; wywo³anie funkcji systemowej
    add esp, 12                  ; zdjêcie 3 argumentów ze stosu

    popa                    ; odtworzenie rejestrów sprzed wywo³ania
    ret                     ; powrót do _main
wyswietl_EAX ENDP
wczytaj_do_EAX PROC
    push ebx                ; zapisujemy tylko rejestry robocze (bez EAX!)
    push ecx
    push edx

    ; wywo³anie funkcji systemowej __read
    push dword PTR 12            ; max iloœæ znaków
    push dword PTR OFFSET obszar ; adres tablicy na znaki
    push dword PTR 0             ; numer urz¹dzenia (0 = klawiatura)
    call __read
    add esp, 12                  ; zdjêcie 3 argumentów ze stosu

    mov eax, 0                   ; tutaj bêdziemy sk³adaæ wynik
    mov ebx, OFFSET obszar       ; wskaŸnik na pierwszy znak w tablicy

pobieraj_znaki:
    mov cl, [ebx]                ; pobranie kolejnego znaku ASCII
    inc ebx                      ; przesuniêcie wskaŸnika na nastêpny znak
    cmp cl, 10                   ; czy naciœniêto Enter (kod 10)?
    je byl_enter                 ; jeœli tak, koñczymy pêtlê
    sub cl, 30H                  ; zamiana znaku ASCII ('0'-'9') na liczbê (0-9)
    movzx ecx, cl                ; rozszerzenie 8-bitowego CL do 32-bitowego ECX
    mul dword PTR dziesiec       ; EAX = EAX * 10 (nadpisuje te¿ EDX!)
    add eax, ecx                 ; dodanie nowej cyfry do wyniku
    jmp pobieraj_znaki

byl_enter:
    pop edx                 ; odtwarzamy rejestry w ODWROTNEJ kolejnoœci
    pop ecx
    pop ebx
    ret                     ; gotowa liczba wraca do _main w rejestrze EAX
wczytaj_do_EAX ENDP


_main PROC
    call wczytaj_do_EAX_hex     ; wpisujesz np. 2A lub ff i wciskasz Enter
    call wyswietl_EAX           ; wypisuje na ekranie 42 lub 255

    push 0
    call _ExitProcess@4
_main ENDP
END