/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#ifndef _NUEFISTRINGUTILS_H_
#define _NUEFISTRINGUTILS_H_

#include "NuefiCommon.h"

// STRING HELPERS:
// -----
UINTN
EFIAPI
NuefiStrLength(
	IN const CHAR16* Str);

UINTN
EFIAPI
NuefiStrSize(
	IN const CHAR16* Str);
// -----

// NUMBER TO STRING (these functions are all inspiration from https://gist.github.com/Belgarion/80b6a178ac9b000d1d85210f9e08accb):
// -----
// Converts an integer to ASCII inside a provided Buffer, and returns it's length
UINT32
EFIAPI
NuefiIToA(
	IN INT32 Value,
	OUT CHAR16* Buffer);

// Converts an unsigned integer to ASCII inside a provided Buffer, and returns it's length
UINT32
EFIAPI
NuefiUToA(
	IN UINT32 Value,
	OUT CHAR16* Buffer);

// Converts a floating point number to ASCII inside a provided Buffer, and returns it's length
UINT32
EFIAPI
NuefiFToA(
	IN float Value,
	OUT CHAR16* Buffer);

// Converts a number to ASCII in hexadecimal notation, and returns it's length
UINT32
EFIAPI
NuefiUToH(
	IN UINTN Value,
	OUT CHAR16* Buffer);

// -----

// STRING TO NUMBER:
// -----
INT32
EFIAPI
NuefiAToI(
	IN const CHAR16* Buffer);

UINT32
EFIAPI
NuefiAToU(
	IN const CHAR16* Buffer);

float
EFIAPI
NuefiAToF(
	IN const CHAR16* Buffer);

// -----

// MISCELLANEOUS:
// -----
BOOLEAN
EFIAPI
NuefiIsDigit(
	IN CHAR16 Char);

BOOLEAN
EFIAPI
NuefiIsHexDigit(
	IN CHAR16 Char);


UINT8
EFIAPI
NuefiHexToNumber(
	IN CHAR16 Char);

CHAR16
EFIAPI
NuefiToUpper(
	IN CHAR16 Char);
// -----

#endif // _NUEFISTRINGUTILS_H_