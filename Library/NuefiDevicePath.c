/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#include <NuefiDevicePath.h>
#include <NuefiStringUtils.h>

VOID
EFIAPI
NuefiSetDevicePathNodeLength(
	IN OUT EFI_DEVICE_PATH_PROTOCOL* DevicePath, 
	IN UINT16 NewLength)
{
	DevicePath->Length[0] = (UINT8)NewLength;
	DevicePath->Length[1] = (UINT8)(NewLength >> 8);
}

UINT16
EFIAPI
NuefiGetDevicePathNodeLength(
	IN EFI_DEVICE_PATH_PROTOCOL* DevicePath)
{
	return (UINT16)DevicePath->Length[0] | ((UINT16)DevicePath->Length[1] << 8);
}

UINTN
EFIAPI
NuefiGetDevicePathSize(
	IN EFI_DEVICE_PATH_PROTOCOL* DevicePath)
{
	UINTN Size = 0;
	EFI_DEVICE_PATH_PROTOCOL* Current = DevicePath;
	while (1)
	{
		if (Current->SubType == END_ENTIRE_DEVICE_PATH_SUBTYPE)
			break;

		UINT16 CurrentSize = NuefiGetDevicePathNodeLength(Current);
		Size += CurrentSize;
		Current = NuefiNextDevicePathNode(Current);
	}
	return Size;
}

EFI_DEVICE_PATH_PROTOCOL*
EFIAPI
NuefiNextDevicePathNode(
	IN EFI_DEVICE_PATH_PROTOCOL* DevicePath)
{
	return (EFI_DEVICE_PATH_PROTOCOL*)((UINT8*)DevicePath + NuefiGetDevicePathNodeLength(DevicePath));
}

EFI_STATUS
EFIAPI
NuefiAddDevicePath(
	IN EFI_BOOT_SERVICES* BootServices, 
	IN EFI_DEVICE_PATH_PROTOCOL* First, 
	IN EFI_DEVICE_PATH_PROTOCOL* Second, 
	OUT EFI_DEVICE_PATH_PROTOCOL** DevicePath)
{
	EFI_STATUS Status = EFI_SUCCESS;
	UINTN FirstSize = NuefiGetDevicePathSize(First);
	UINTN SecondSize = NuefiGetDevicePathSize(Second);

	Status = BootServices->AllocatePool(EfiBootServicesData, FirstSize + SecondSize + sizeof(**DevicePath), DevicePath);
	if (EFI_ERROR(Status))
		return Status;

	UINT8* Current = (UINT8*)*DevicePath;
	BootServices->CopyMem(Current, First, FirstSize);
	Current += FirstSize;
	BootServices->CopyMem(Current, Second, SecondSize);
	NuefiTerminateDevicePath((EFI_DEVICE_PATH_PROTOCOL*)Current);
	return Status;
}

VOID
EFIAPI
NuefiTerminateDevicePath(
	IN OUT EFI_DEVICE_PATH_PROTOCOL* DevicePath)
{
	DevicePath = NuefiNextDevicePathNode(DevicePath);
	DevicePath->Type = END_DEVICE_PATH_TYPE;
	DevicePath->SubType = END_ENTIRE_DEVICE_PATH_SUBTYPE;
	NuefiSetDevicePathNodeLength(DevicePath, sizeof(*DevicePath));
}

EFI_STATUS
EFIAPI
NuefiCreateFileDevicePath(
	IN EFI_BOOT_SERVICES* BootServices,
	IN EFI_HANDLE DeviceHandle,
	IN const CHAR16* FileName,
	OUT EFI_DEVICE_PATH_PROTOCOL** DevicePath)
{
	EFI_STATUS Status = EFI_SUCCESS;
	UINTN Size = 0;

	EFI_DEVICE_PATH_PROTOCOL* DeviceHandlePath;
	UINTN DeviceHandlePathSize;
	if (DeviceHandle)
	{
		EFI_GUID DevicePathGuid = EFI_DEVICE_PATH_PROTOCOL_GUID;
		Status = BootServices->HandleProtocol(DeviceHandle, &DevicePathGuid, &DeviceHandlePath);
		if (EFI_ERROR(Status))
			return Status;

		DeviceHandlePathSize = NuefiGetDevicePathSize(DeviceHandlePath);
		Size += DeviceHandlePathSize;
	}

	UINTN StrSize = NuefiStrSize(FileName);
	UINTN FilePathNodeLength = SIZE_OF_FILEPATH_DEVICE_PATH + StrSize;
	if (FilePathNodeLength > 0xFFFF) // device path sizes are 16-bit integers
		return EFI_OUT_OF_RESOURCES;

	Size += FilePathNodeLength;
	Size += sizeof(EFI_DEVICE_PATH_PROTOCOL); // terminating node

	Status = BootServices->AllocatePool(EfiBootServicesData, Size, DevicePath);
	if (EFI_ERROR(Status))
		return Status;

	EFI_DEVICE_PATH_PROTOCOL* Current = *DevicePath;
	if (DeviceHandle)
	{
		BootServices->CopyMem(Current, DeviceHandlePath, DeviceHandlePathSize);
		Current = (EFI_DEVICE_PATH_PROTOCOL*)((UINT8*)Current + DeviceHandlePathSize);
	}

	FILEPATH_DEVICE_PATH* FilePath = (FILEPATH_DEVICE_PATH*)Current;
	NuefiSetDevicePathNodeLength(&FilePath->Header, (UINT16)FilePathNodeLength);
	FilePath->Header.Type = MEDIA_DEVICE_PATH;
	FilePath->Header.SubType = MEDIA_FILEPATH_DP;
	BootServices->CopyMem(FilePath->PathName, (CHAR16*)FileName, StrSize);
	NuefiTerminateDevicePath((EFI_DEVICE_PATH_PROTOCOL*)&FilePath->Header);
	return Status;
}