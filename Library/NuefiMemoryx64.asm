;
;
;	NUEFI Library
;	Contains helper functions that I personally find useful
;	© Nasir "Nassic" W. (@nasiratif on GitHub)
;
;

.CODE

NuefiCopy PROC
	mov rdi, rcx ; dest
	mov rsi, rdx ; src
	mov rcx, r8 ; size
	rep movsb
	ret
NuefiCopy ENDP

END