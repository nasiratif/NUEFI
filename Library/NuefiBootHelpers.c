/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#include <NuefiBootHelpers.h>

/*

---------- UTILITY FUNCTIONS ----------

*/

EFI_STATUS
EFIAPI
NuefiUtilityTryExitBootServices(
	IN EFI_BOOT_SERVICES* BootServices,
	IN EFI_HANDLE ImageHandle,
	OUT NUEFI_MEMORY_MAP* MemoryMap)
{
	EFI_STATUS Status = BootServices->GetMemoryMap(&MemoryMap->EfiMemoryMapSize, MemoryMap->EfiMemoryMap, &MemoryMap->MapKey, &MemoryMap->DescriptorSize, &MemoryMap->DescriptorVersion);
	if (Status == EFI_BUFFER_TOO_SMALL)
	{
		if (MemoryMap->EfiMemoryMap)
			BootServices->FreePool(MemoryMap->EfiMemoryMap);

		Status = BootServices->AllocatePool(EfiRuntimeServicesData, MemoryMap->EfiMemoryMapSize, &MemoryMap->EfiMemoryMap);
		if (EFI_ERROR(Status))
			return Status;

		return NuefiUtilityTryExitBootServices(BootServices, ImageHandle, MemoryMap);
	}
	else if (EFI_ERROR(Status))
	{
		return Status;
	}

	Status = BootServices->ExitBootServices(ImageHandle, MemoryMap->MapKey);
	if (EFI_ERROR(Status))
		return NuefiUtilityTryExitBootServices(BootServices, ImageHandle, MemoryMap);

	return Status;
}

/*

---------- BOOT HELPER FUNCTIONS ----------

*/

EFI_STATUS
EFIAPI
NuefiExitBootServices(
	IN EFI_BOOT_SERVICES* BootServices,
	IN EFI_HANDLE ImageHandle,
	OUT NUEFI_MEMORY_MAP* MemoryMap)
{
	EFI_STATUS Status;
	MemoryMap->EfiMemoryMap = NULL;
	MemoryMap->EfiMemoryMapSize = 0;
	Status = NuefiUtilityTryExitBootServices(BootServices, ImageHandle, MemoryMap);
	if (EFI_ERROR(Status) && MemoryMap->EfiMemoryMap)
		BootServices->FreePool(MemoryMap->EfiMemoryMap);

	return Status;
}