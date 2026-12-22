/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#include <NuefiProtocol.h>

EFI_HANDLE
EFIAPI
NuefiGetDeviceHandle(
	IN EFI_BOOT_SERVICES* BootServices,
	IN EFI_HANDLE ImageHandle)
{
	EFI_GUID LoadedImageGuid = EFI_LOADED_IMAGE_PROTOCOL_GUID;
	EFI_LOADED_IMAGE_PROTOCOL* LoadedImage;
	EFI_STATUS Status = BootServices->HandleProtocol(ImageHandle, &LoadedImageGuid, &LoadedImage);
	if (EFI_ERROR(Status))
		return NULL;

	return LoadedImage->DeviceHandle;
}

CHAR16*
EFIAPI
NuefiGetImageFilePath(
	IN EFI_BOOT_SERVICES* BootServices,
	IN EFI_HANDLE imageHandle)
{
	EFI_GUID LoadedImageGuid = EFI_LOADED_IMAGE_PROTOCOL_GUID;
	EFI_LOADED_IMAGE_PROTOCOL* LoadedImage;
	EFI_STATUS Status = BootServices->HandleProtocol(imageHandle, &LoadedImageGuid, &LoadedImage);
	if (EFI_ERROR(Status))
		return NULL;

	return NuefiGetImageFilePathFromProtocol(LoadedImage);
}

CHAR16*
EFIAPI
NuefiGetImageFilePathFromProtocol(
	IN EFI_LOADED_IMAGE_PROTOCOL* LoadedImage)
{
	FILEPATH_DEVICE_PATH* FilePathDevicePath = (FILEPATH_DEVICE_PATH*)LoadedImage->FilePath;
	if (FilePathDevicePath->Header.Type != MEDIA_DEVICE_PATH || FilePathDevicePath->Header.SubType != MEDIA_FILEPATH_DP)
		return NULL; // not a file path device path

	return FilePathDevicePath->PathName;
}