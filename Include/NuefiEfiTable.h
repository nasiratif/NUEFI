/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#ifndef _NUEFIEFITABLE_H_
#define _NUEFIEFITABLE_H_

#include "NuefiCommon.h"

VOID*
EFIAPI
NuefiGetEfiTable(
	IN EFI_SYSTEM_TABLE* SystemTable, 
	IN const EFI_GUID* Guid);

#endif // _NUEFIEFITABLE_H_