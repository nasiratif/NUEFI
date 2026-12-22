;
;
;	NUEFI Library
;	Contains helper functions that I personally find useful
;	© Nasir "Nassic" W. (@nasiratif on GitHub)
;
;

.MODEL FLAT, C

.CODE

NuefiCopy PROC
	mov edi, [esp+4] ; dest
	mov esi, [esp+8] ; src
	mov ecx, [esp+12] ; size
	rep movsb
	ret
NuefiCopy ENDP

END