/*

	NUEFI Library
	Contains helper functions that I personally find useful
	© Nasir "Nassic" W. (@nasiratif on GitHub)

 */

#ifndef _NUEFICOMMON_H_
#define _NUEFICOMMON_H_

#include <Uefi.h>
#include <Protocol/LoadedImage.h>

#if !defined(_M_AMD64) && !defined( _M_IX86)
#error Currently, the NUEFI library can only be compiled under MSVC x86/x86_64.
#endif

// Needed symbols for MSVC:
// -----
extern int _fltused;
// -----

#endif // _NUEFICOMMON_H_