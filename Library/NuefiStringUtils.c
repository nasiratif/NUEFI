/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#include <NuefiStringUtils.h>

/*

---------- UTILITY FUNCTIONS ----------

*/

UINT32
EFIAPI
NuefiUtilityIToA(
	IN INT32 Value,
	OUT CHAR16* Buffer)
{
	UINT32 Index = 0;
	INT32 Digit = Value % 10;
	if (Value >= 0)
	{
		if (Value >= 10)
			Index += NuefiUtilityIToA(Value / 10, Buffer);
	}
	else
	{
		Digit = -Digit;
		if (Value <= -10)
			Index += NuefiUtilityIToA(Value / 10, Buffer);
	}

	Buffer[Index] = L'0' + (CHAR16)Digit;
	return Index + 1;
}

UINT32
EFIAPI
NuefiUtilityIToA64(
	IN INT64 Value, 
	OUT CHAR16* Buffer)
{
	UINT32 Index = 0;
	INT64 Digit = Value % 10;
	if (Value >= 0)
	{
		if (Value >= 10)
			Index += NuefiUtilityIToA64(Value / 10, Buffer);
	}
	else
	{
		Digit = -Digit;
		if (Value <= -10)
			Index += NuefiUtilityIToA64(Value / 10, Buffer);
	}

	Buffer[Index] = L'0' + (CHAR16)Digit;
	return Index + 1;
}

UINT32
EFIAPI
NuefiUtilityUToA(
	IN UINT32 Value, 
	OUT CHAR16* Buffer)
{
	UINT32 Index = 0;
	UINT32 i = Value % 10;
	if (Value >= 10)
		Index += NuefiUtilityUToA(Value / 10, Buffer);

	Buffer[Index] = (CHAR16)i + L'0';
	return Index + 1;
}

/*

---------- STRING HELPERS ----------

*/

UINTN
EFIAPI
NuefiStrLength(
	IN const CHAR16* Str)
{
	UINTN Length = 0;
	while (*(Str++))
		Length++;
	return Length;
}

UINTN
EFIAPI
NuefiStrSize(
	IN const CHAR16* Str)
{
	return (NuefiStrLength(Str) + 1) * sizeof(CHAR16);
}

/*

---------- NUMBER TO STRING ----------

*/

UINT32
EFIAPI
NuefiIToA(
	IN INT32 Value, 
	OUT CHAR16* Buffer)
{
	UINT32 Length = 0;
	if (Value < 0)
		Buffer[Length++] = L'-';

	Length += NuefiUtilityIToA(Value, Buffer + Length);
	Buffer[Length] = '\0';
	return Length;
}

UINT32
EFIAPI
NuefiUToA(
	IN UINT32 value,
	OUT CHAR16* buffer)
{
	UINT32 Length = NuefiUtilityUToA(value, buffer);
	buffer[Length] = L'\0';
	return Length;
}

UINT32
EFIAPI
NuefiFToA(
	IN float Value,
	OUT CHAR16* Buffer)
{
	UINT32 Length = 0;
	if (Value < 0.0f)
		Buffer[Length++] = L'-';

	INT64 ValueInteger = (INT64)Value;
	INT64 Fractional = (INT64)((float)(Value - (INT64)Value) * 100000000.0f);

	Length += NuefiUtilityIToA64(ValueInteger, Buffer + Length);

	if (Fractional)
	{
		Buffer[Length++] = L'.';

		CHAR16 FractionalString[32];
		UINT32 FractionalLength = NuefiUtilityIToA64(Fractional, FractionalString);

		if (FractionalLength < 8)
		{
			UINT32 LeadingZerosCount = 8u - FractionalLength;
			for (UINT32 i = 0; i < LeadingZerosCount; ++i)
				Buffer[Length++] = L'0';
		}

		BOOLEAN NonTrailingFound = FALSE;
		UINT32 Pos = Length;
		for (UINT32 i = FractionalLength; i--;)
		{
			if (FractionalString[i] == L'0' && !NonTrailingFound)
				continue;
			NonTrailingFound = TRUE;

			Buffer[Pos + i] = FractionalString[i];
			Length++;
		}
	}

	Buffer[Length] = L'\0';
	return Length;
}

UINT32
EFIAPI
NuefiUToH(
	IN UINTN Value,
	OUT CHAR16* Buffer)
{
	// TODO: should probably truncate leading zeros?

	*Buffer = L'\0';

	const UINTN BitOffset = (sizeof(Value) * 8) - 8;
	const UINTN Shift = 4 + BitOffset;
	const UINTN MaxBits = sizeof(Value) * 8;

	UINT32 CharactersWritten = 0, ShiftCount = 0;
	UINTN HighByte = Value;
	while (ShiftCount < MaxBits)
	{
		UINTN CurrentByte = HighByte >> Shift;
		*(Buffer++) = (CHAR16)(CurrentByte < 0xA ?
			L'0' + CurrentByte :
			L'A' + (CurrentByte - 0xA));
		HighByte <<= 4;
		ShiftCount += 4;
		CharactersWritten++;
	}
	*Buffer = L'\0';
	return CharactersWritten;
}

/*

---------- STRING TO NUMBER ----------

*/

INT32
EFIAPI
NuefiAToI(
	IN const CHAR16* Buffer)
{
	INT32 Value, Sign;
	BOOLEAN Hex;
	const CHAR16* StrChar = Buffer;

	if (*StrChar == L'\0')
	{
		return 0;
	}
	else if (*StrChar == L'-')
	{
		StrChar++;
		Sign = -1;
	}
	else
	{
		Sign = 1;
		if (*StrChar == L'+')
			StrChar++;
	}

	if (!NuefiIsDigit(*StrChar))
		return 0;

	if (*StrChar == L'0' && *(StrChar + 1) == L'x')
	{
		Hex = TRUE;
		StrChar++;
	}
	else
	{
		Hex = FALSE;
	}

	if (Hex)
	{
		UINT32 HexValue = 0;
		UINT32 DigitCount = 0;
		while (*(++StrChar))
		{
			if (!NuefiIsHexDigit(*StrChar) || DigitCount >= sizeof(HexValue) * 8)
				return (INT32)HexValue * Sign;

			HexValue = (HexValue << 4) | NuefiHexToNumber(*StrChar);
			DigitCount += 4;
		}
		return (INT32)HexValue * Sign;
	}
	else
	{
		Value = (*StrChar - L'0') * Sign;
		while (*(++StrChar))
		{
			if (!NuefiIsDigit(*StrChar) || Value > 214748364 || Value < -214748364)
				return Value;

			Value *= 10;

			INT32 Digit = *StrChar - L'0';
			if (Sign == 1)
				Value += Value < 2147483640 || Digit <= 7 ?
				Digit :
				7;
			else
				Value += Value < -2147483640 || Digit <= 8 ?
				Digit * -1 :
				-8;
		}
		return Value;
	}
}

UINT32
EFIAPI
NuefiAToU(
	IN const CHAR16* Buffer)
{
	UINT32 Value;
	BOOLEAN Hex;
	const CHAR16* StrChar = Buffer;

	if (*StrChar == L'\0')
		return 0;
	else if (*StrChar == L'-' || *StrChar == L'+')
		StrChar++;

	if (!NuefiIsDigit(*StrChar))
		return 0;

	if (*StrChar == L'0' && *(StrChar + 1) == L'x')
	{
		Hex = TRUE;
		StrChar++;
	}
	else
	{
		Hex = FALSE;
	}

	if (Hex)
	{
		Value = 0;

		UINT32 DigitCount = 0;
		while (*(++StrChar))
		{
			if (!NuefiIsHexDigit(*StrChar) || DigitCount >= sizeof(Value) * 8)
				return Value;

			Value = (Value << 4) | NuefiHexToNumber(*StrChar);
			DigitCount += 4;
		}
		return Value;
	}
	else
	{
		Value = *StrChar - L'0';
		while (*(++StrChar))
		{
			if (!NuefiIsDigit(*StrChar) || Value > 429496729)
			{
				return Value;
			}
			Value *= 10;

			UINT32 Digit = *StrChar - L'0';
			Value += Value < 4294967290 || Digit <= 5 ?
				Digit :
				5;
		}
		return Value;
	}
}

float
EFIAPI
NuefiAToF(
	IN const CHAR16* Buffer)
{
	float Value, Sign;
	BOOLEAN Hex;
	const CHAR16* StrChar = Buffer;

	if (*StrChar == L'\0')
	{
		return 0.0f;
	}
	else if (*StrChar == L'-')
	{
		StrChar++;
		Sign = -1.0f;
	}
	else
	{
		Sign = 1.0f;
		if (*StrChar == L'+')
			StrChar++;
	}

	if (!NuefiIsDigit(*StrChar))
		return 0.0f;

	if (*StrChar == L'0' && *(StrChar + 1) == L'x')
	{
		Hex = TRUE;
		StrChar++;
	}
	else
	{
		Hex = FALSE;
	}

	if (Hex)
	{
		UINT32 HexValue = 0;
		UINT32 DigitCount = 0;
		while (*(++StrChar))
		{
			if (!NuefiIsHexDigit(*StrChar) || DigitCount >= sizeof(HexValue) * 8)
				return (float)HexValue * Sign;

			HexValue = (HexValue << 4) | NuefiHexToNumber(*StrChar);
			DigitCount += 4;
		}
		return (float)HexValue * Sign;
	}
	else
	{
		Value = (float)(*StrChar - L'0') * Sign;

		BOOLEAN HasFractional = FALSE;
		// Extract integer part:
		while (*(++StrChar))
		{
			if (*StrChar == L'.')
			{
				HasFractional = TRUE;
				break;
			}
			else if (!NuefiIsDigit(*StrChar))
			{
				return Value;
			}

			Value *= 10.0f;
			Value += (*StrChar - L'0') * Sign;
		}
		if (HasFractional)
		{
			float Fractional = 0.0f;
			float Div = 10.0f;

			BOOLEAN foundNonTrailing = FALSE;
			while (*(++StrChar))
			{
				if (*StrChar == L'0' && !foundNonTrailing)
				{
					Div *= 10.0f;
					continue;
				}
				else if (!NuefiIsDigit(*StrChar))
				{
					Value += Fractional * Sign;
					return Value;
				}

				foundNonTrailing = TRUE;

				Fractional += (float)(*StrChar - L'0') / Div;
				Div *= 10.0f;
			}
			Value += Fractional * Sign;
		}
		return Value;
	}
}

/*

---------- MISCELLANEOUS ----------

*/

BOOLEAN
EFIAPI
NuefiIsDigit(
	IN CHAR16 Char)
{
	return Char >= L'0' && Char <= L'9';
}

BOOLEAN
EFIAPI
NuefiIsHexDigit(
	IN CHAR16 Char)
{
	CHAR16 CharUpper = NuefiToUpper(Char);
	return NuefiIsDigit(CharUpper) || (CharUpper >= L'A' && CharUpper <= L'F');
}


UINT8
EFIAPI
NuefiHexToNumber(
	IN CHAR16 Char)
{
	CHAR16 CharUpper = NuefiToUpper(Char);
	if (NuefiIsDigit(CharUpper))
	{
		return CharUpper - L'0';
	}
	else if (CharUpper >= L'A' && CharUpper <= L'F')
	{
		return CharUpper - L'7'; // L'A' - 10 == L'7'
	}
	else
	{
		return 0;
	}
}

CHAR16
EFIAPI
NuefiToUpper(
	IN CHAR16 Char)
{
	return Char >= L'a' && Char <= L'z' ? Char - 32 : Char;
}