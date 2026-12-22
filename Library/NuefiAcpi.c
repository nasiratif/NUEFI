/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#include <NuefiAcpi.h>
#include <NuefiEfiTable.h>
#include <NuefiMemory.h>

EFI_ACPI_1_0_ROOT_SYSTEM_DESCRIPTION_POINTER*
EFIAPI
NuefiGetAcpi10Rsdp(
	IN EFI_SYSTEM_TABLE* SystemTable)
{
	static const EFI_GUID Acpi10TableGuid =
	{
		0xEB9D2D30, 0x2D88, 0x11D3,
		{ 0x9A, 0x16, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }
	};
	return (EFI_ACPI_1_0_ROOT_SYSTEM_DESCRIPTION_POINTER*)NuefiGetEfiTable(SystemTable, &Acpi10TableGuid);
}

EFI_ACPI_2_0_ROOT_SYSTEM_DESCRIPTION_POINTER*
EFIAPI
NuefiGetAcpi20Rsdp(
	IN EFI_SYSTEM_TABLE* SystemTable)
{
	static const EFI_GUID Acpi20TableGuid =
	{ 
		0x8868E871, 0xE4F1, 0x11D3, 
		{ 0xBC, 0x22, 0x00, 0x80, 0xC7, 0x3C, 0x88, 0x81 } 
	};
	return (EFI_ACPI_2_0_ROOT_SYSTEM_DESCRIPTION_POINTER*)NuefiGetEfiTable(SystemTable, &Acpi20TableGuid);
}


UINT32
EFIAPI
NuefiGetAcpiEntryCount(
	IN EFI_ACPI_DESCRIPTION_HEADER* Table)
{
	return (Table->Length - sizeof(*Table)) / 8;
}

VOID*
EFIAPI
NuefiGetAcpiEntry(
	IN EFI_ACPI_DESCRIPTION_HEADER* Table,
	IN UINT32 Index)
{
	return Index < NuefiGetAcpiEntryCount(Table) ? (VOID*)((UINT64*)(Table + 1))[Index] : NULL;
}

VOID*
EFIAPI
NuefiGetAcpiEntryFromSignature(
	IN EFI_ACPI_DESCRIPTION_HEADER* Table,
	IN UINT32 Signature)
{
	UINTN EntriesCount = NuefiGetAcpiEntryCount(Table);
	UINT64* Entries = (UINT64*)(Table + 1);
	for (UINTN k = 0; k < EntriesCount; ++k)
	{
		VOID* Entry = (VOID*)Entries[k];
		if (NuefiIsMemoryEqual(&Signature, Entry, sizeof(Signature)))
			return Entry;
	}
	return NULL;
}
