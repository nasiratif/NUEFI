/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#ifndef _NUEFIPRINT_H_
#define _NUEFIPRINT_H_

#include "NuefiCommon.h"
#include "NuefiStringUtils.h"

VOID
EFIAPI
NuefiPrintI32(
	IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* ConOut, 
	IN INT32 Value);

VOID
EFIAPI
NuefiPrintU32(
	IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* ConOut,
	IN UINT32 Value);

VOID
EFIAPI
NuefiPrintFloat(
	IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* ConOut,
	IN float Value);

VOID
EFIAPI
NuefiPrintHex(
	IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* ConOut,
	IN UINTN Value);

#endif // _NUEFIPRINT_H_