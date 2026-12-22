/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#ifndef _NUEFIACPI_H_
#define _NUEFIACPI_H_

#include "NuefiCommon.h"

EFI_ACPI_1_0_ROOT_SYSTEM_DESCRIPTION_POINTER*
EFIAPI
NuefiGetAcpi10Rsdp(
	IN EFI_SYSTEM_TABLE* SystemTable);

EFI_ACPI_2_0_ROOT_SYSTEM_DESCRIPTION_POINTER*
EFIAPI
NuefiGetAcpi20Rsdp(
	IN EFI_SYSTEM_TABLE* SystemTable);

// Returns the number of entries in either an RSDT or XSDT
UINT32
EFIAPI
NuefiGetAcpiEntryCount(
	IN EFI_ACPI_DESCRIPTION_HEADER* Table);

// Returns an RSDT or XSDT entry by it's index
VOID*
EFIAPI
NuefiGetAcpiEntry(
	IN EFI_ACPI_DESCRIPTION_HEADER* Table,
	IN UINT32 Index);

// Returns an RSDT or XSDT entry by it's signature
VOID*
EFIAPI
NuefiGetAcpiEntryFromSignature(
	IN EFI_ACPI_DESCRIPTION_HEADER* Table,
	IN UINT32 Signature);

#endif // _NUEFIACPI_H_