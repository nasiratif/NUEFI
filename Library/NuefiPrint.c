/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#include <NuefiPrint.h>

VOID
EFIAPI
NuefiPrintI32(
	IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* ConOut,
	IN INT32 Value)
{
	CHAR16 Buffer[32];
	NuefiIToA(Value, Buffer);
	ConOut->OutputString(ConOut, Buffer);
}

VOID
EFIAPI
NuefiPrintU32(
	IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* ConOut,
	IN UINT32 Value)
{
	CHAR16 Buffer[32];
	NuefiUToA(Value, Buffer);
	ConOut->OutputString(ConOut, Buffer);
}

VOID
EFIAPI
NuefiPrintFloat(
	IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* ConOut,
	IN float Value)
{
	CHAR16 Buffer[64];
	NuefiFToA(Value, Buffer);
	ConOut->OutputString(ConOut, Buffer);
}

VOID
EFIAPI
NuefiPrintHex(
	IN EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL* ConOut,
	IN UINTN Value)
{
	CHAR16 Buffer[48];
	NuefiUToH(Value, Buffer);
	ConOut->OutputString(ConOut, Buffer);
}