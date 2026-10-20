; program przyk³adowy (wersja 32-bitowa)
.686
.model flat
extern _ExitProcess@4 : PROC
extern _MessageBoxW@16 : PROC
public _main
.data
	tytul dw 'Z', 'n', 'a', 'k', 'i', 0
	tresc dw 'T', 'o', ' ', 'j', 'e', 's', 't', ' ', 'p', 'i', 'e', 's', 0D83DH, 0DC15H, ' ', 'i' , ' ', 'k', 'o', 't', 0D83DH, 0DC08H, 0
.code
_main PROC
	push 0
	push OFFSET tytul
	push OFFSET tresc
	push 0
	call _MessageBoxW@16
	push 0
call _ExitProcess@4
_main ENDP
END