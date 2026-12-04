/*
The zlib/libpng License

Copyright (c) 2026 OIS contributors

This software is provided 'as-is', without any express or implied warranty. In no event will
the authors be held liable for any damages arising from the use of this software.

Permission is granted to anyone to use this software for any purpose, including commercial
applications, and to alter it and redistribute it freely, subject to the following
restrictions:

    1. The origin of this software must not be misrepresented; you must not claim that
		you wrote the original software. If you use this software in a product,
		an acknowledgment in the product documentation would be appreciated but is
		not required.

    2. Altered source versions must be plainly marked as such, and must not be
		misrepresented as being the original software.

    3. This notice may not be removed or altered from any source distribution.
*/
#ifndef OIS_Win32XInput_H
#define OIS_Win32XInput_H

#include "OISPrereqs.h"
#include "win32/Win32Prereqs.h"

#ifdef OIS_WIN32_XINPUT_SUPPORT
namespace OIS
{
	//! XInput entry points, loaded at runtime from the newest XInput DLL present
	//! (xinput1_4.dll, xinput1_3.dll or xinput9_1_0.dll) so that OIS does not
	//! require the legacy DirectX runtime. When no XInput DLL can be loaded, every
	//! controller is reported as not connected and DirectInput is used instead.
	namespace Win32XInput
	{
		//! Wraps XInputGetState
		DWORD getState(DWORD userIndex, XINPUT_STATE* state);

		//! Wraps XInputSetState
		DWORD setState(DWORD userIndex, XINPUT_VIBRATION* vibration);
	}
}
#endif

#endif //OIS_Win32XInput_H
