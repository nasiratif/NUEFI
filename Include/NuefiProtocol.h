/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#ifndef _NUEFIPROTOCOL_H_
#define _NUEFIPROTOCOL_H_

#include "NuefiCommon.h"

EFI_HANDLE
EFIAPI
NuefiGetDeviceHandle(
	IN EFI_BOOT_SERVICES* BootServices,
	IN EFI_HANDLE ImageHandle);

CHAR16*
EFIAPI
NuefiGetImageFilePath(
	IN EFI_BOOT_SERVICES* BootServices,
	IN EFI_HANDLE ImageHandle);

CHAR16*
EFIAPI
NuefiGetImageFilePathFromProtocol(
	IN EFI_LOADED_IMAGE_PROTOCOL* LoadedImage);

#endif // _NUEFIPROTOCOL_H_