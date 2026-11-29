.686
.model flat
public _plus_jeden
public _liczba_przeciwna
.code
_plus_jeden PROC
	push ebp ; zapisanie zawartoœci EBP na stosie
	mov ebp,esp ; kopiowanie zawartoœci ESP do EBP
	push ebx ; przechowanie zawartoœci rejestru EBX
	mov ebx, [ebp+8]
	mov eax, [ebx] ; odczytanie wartoœci zmiennej
	inc eax ; dodanie 1
	mov [ebx], eax ; odes³anie wyniku do zmiennej
	pop ebx
	pop ebp
	ret
_plus_jeden ENDP
_liczba_przeciwna PROC
	push ebp
	mov ebp,esp
	push ebx
	mov ebx, [ebp+8]
	mov eax, [ebx]
	neg eax
	mov [ebx], eax
	pop ebx
	pop ebp
	ret
_liczba_przeciwna ENDP

 END
