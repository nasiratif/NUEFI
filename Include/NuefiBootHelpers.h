/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#ifndef _NUEFIBOOTHELPERS_H_
#define _NUEFIBOOTHELPERS_H_

#include "NuefiCommon.h"

// Describes a memory map as used by ExitBootServices()
typedef struct
{
	UINTN EfiMemoryMapSize;
	EFI_MEMORY_DESCRIPTOR* EfiMemoryMap;
	UINTN MapKey;
	UINTN DescriptorSize;
	UINT32 DescriptorVersion;
} NUEFI_MEMORY_MAP;

// Exit boot services & return a system memory map allocated
// under a EfiRuntimeServicesData pool type
EFI_STATUS
EFIAPI
NuefiExitBootServices(
	IN EFI_BOOT_SERVICES* BootServices,
	IN EFI_HANDLE ImageHandle,
	OUT NUEFI_MEMORY_MAP* MemoryMap);

#endif // _NUEFIBOOTHELPERS_H_