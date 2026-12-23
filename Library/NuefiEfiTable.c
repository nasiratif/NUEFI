/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#include <NuefiEfiTable.h>
#include <NuefiMemory.h>

VOID*
EFIAPI
NuefiGetEfiTable(
	IN EFI_SYSTEM_TABLE* SystemTable,
	IN const EFI_GUID* Guid)
{
	for (UINTN i = 0; i < SystemTable->NumberOfTableEntries; ++i)
	{
		EFI_CONFIGURATION_TABLE* Table = &SystemTable->ConfigurationTable[i];
		if (NuefiIsMemoryEqual(Guid, &Table->VendorGuid, sizeof(EFI_GUID)))
			return Table->VendorTable;
	}
	return NULL;
}