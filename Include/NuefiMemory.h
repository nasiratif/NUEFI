/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#ifndef _NUEFIMEMORY_H_
#define _NUEFIMEMORY_H_

#include "NuefiCommon.h"

// Zero-out memory
VOID
EFIAPI
NuefiZero(
	OUT VOID* Dest, 
	IN UINTN Size);

// Copy memory using rep movsb, thus this is implemented in assembly
VOID
EFIAPI
NuefiCopy(
	OUT VOID* Dest,
	IN const VOID* Src,
	IN UINTN Size);

// Determines if memory contents differ
BOOLEAN
EFIAPI
NuefiIsMemoryEqual(
	IN const VOID* First,
	IN const VOID* Second,
	IN UINTN Size);

#endif // _NUEFIMEMORY_H_