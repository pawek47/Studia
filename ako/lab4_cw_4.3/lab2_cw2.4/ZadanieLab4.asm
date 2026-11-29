.686
.model flat
PUBLIC _odejmij_jeden
.code
_odejmij_jeden PROC
	push ebp
	mov ebp, esp
	push ebx
	push edx
	mov ebx, [ebp + 8] ; pobranie argumentu
	mov edx, [ebx]
	mov eax, [edx]
	dec eax
	mov [edx], eax
	pop edx
	pop ebx
	pop ebp 
	ret
_odejmij_jeden ENDP

 END
