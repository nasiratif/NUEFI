# NUEFI

NUEFI is my own minimal UEFI distribution for UEFI development under *Visual Studio 2026*.

This is made primarily for personal use, and it would be no shocker to me if no one wanted to do UEFI development in Visual Studio :) But I thought this was the most convenient approach for me personally, as I found [EDK II](https://github.com/tianocore/edk2) too bloated for my purposes, difficult to compile & inconvenient to debug with.

The distribution includes the standard UEFI headers (see below) as well as some small helper libraries (written by me) that I personally find useful.

The core UEFI headers in the **Include/Uefi** directory are taken from [EDK II](https://github.com/tianocore/edk2).

[A template project can be found here.](https://github.com/nasiratif/NUEFIHelloWorld)