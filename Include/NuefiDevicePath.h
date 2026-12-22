/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#ifndef _NUEFIDEVICEPATH_H_
#define _NUEFIDEVICEPATH_H_

#include "NuefiCommon.h"

VOID
EFIAPI
NuefiSetDevicePathNodeLength(
	IN OUT EFI_DEVICE_PATH_PROTOCOL* DevicePath, 
	IN UINT16 NewLength);

UINT16
EFIAPI
NuefiGetDevicePathNodeLength(
	IN EFI_DEVICE_PATH_PROTOCOL* DevicePath);

// Returns the total byte size of a device path (excluding it's terminating node)
UINTN
EFIAPI
NuefiGetDevicePathSize(
	IN EFI_DEVICE_PATH_PROTOCOL* DevicePath);

EFI_DEVICE_PATH_PROTOCOL*
EFIAPI
NuefiNextDevicePathNode(
	IN EFI_DEVICE_PATH_PROTOCOL* DevicePath);

// Appends a second device path onto a first device path, in a newly-allocated pool returned in out
EFI_STATUS
EFIAPI
NuefiAddDevicePath(
	IN EFI_BOOT_SERVICES* BootServices, 
	IN EFI_DEVICE_PATH_PROTOCOL* First, 
	IN EFI_DEVICE_PATH_PROTOCOL* Second, 
	OUT EFI_DEVICE_PATH_PROTOCOL** DevicePath);

// Appends a terminating device path node onto an existing device path pointer
// This requires that the device path protocol's buffer is already of enough size to hold the terminating device path!
VOID
EFIAPI
NuefiTerminateDevicePath(
	IN OUT EFI_DEVICE_PATH_PROTOCOL* DevicePath);

// Creates a file device path from a device handle in a newly-allocated pool returned in out
EFI_STATUS
EFIAPI
NuefiCreateFileDevicePath(
	IN EFI_BOOT_SERVICES* BootServices, 
	OPTIONAL EFI_HANDLE DeviceHandle, 
	IN const CHAR16* FileName, 
	OUT EFI_DEVICE_PATH_PROTOCOL** DevicePath);

#endif // _NUEFIDEVICEPATH_H_