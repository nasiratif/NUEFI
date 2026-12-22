/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#include "NuefiMemory.h"

VOID
EFIAPI
NuefiZero(
	OUT VOID* Dest, 
	IN UINTN Size)
{
	UINT8* Start = (UINT8*)Dest;
	UINT8* End = Start + Size;
	while (Start < End)
		*(Start++) = 0x0;
}

BOOLEAN
EFIAPI
NuefiIsMemoryEqual(
	IN const VOID* First,
	IN const VOID* Second,
	IN UINTN Size)
{
	for (UINTN i = 0; i < Size; ++i)
		if (((UINT8*)First)[i] != ((UINT8*)Second)[i])
			return FALSE;

	return TRUE;
}
