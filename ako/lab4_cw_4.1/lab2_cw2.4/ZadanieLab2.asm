.686
.model flat
public _szukaj_max

.code
_szukaj_max PROC
    push ebp            ; zapisanie zawartoœci EBP na stosie
    mov ebp, esp        ; kopiowanie zawartoœci ESP do EBP

    mov eax, [ebp+8]    ; liczba x
    cmp eax, [ebp+12]   ; porównanie liczb x i y
    jge x_wieksza       ; skok, gdy x >= y

    mov eax, [ebp+12]   ; liczba y
    cmp eax, [ebp+16]   ; porównanie liczb y i z
    jge y_wieksza       ; skok, gdy y >= z

    mov eax, [ebp+16]   ; liczba z
    cmp eax, [ebp+20]   ; porównanie liczb z i w
    jge zakoncz
wpisz_w:
    mov eax, [ebp+20]   ; liczba w
zakoncz:
    pop ebp
    ret

x_wieksza:
    cmp eax, [ebp+16]   ; porównanie x i z
    jge x_wieksza_niz_z         ; skok, gdy x >= z
    mov eax, [ebp+16]   ; liczba z
    cmp eax, [ebp+20]   ; porównanie z i w
    jge zakoncz
    jmp wpisz_w
x_wieksza_niz_z:
    cmp eax, [ebp+20]   ; porównanie x i w
    jge zakoncz         ; skok, gdy x >= w
    jmp wpisz_w
y_wieksza:
    mov eax, [ebp+12]   ; liczba y
    cmp eax, [ebp+20]   ; porównanie y i w
    jge zakoncz         ; skok, gdy y >= w
    jmp wpisz_w
_szukaj_max ENDP
END