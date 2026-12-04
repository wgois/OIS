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
#include "win32/Win32XInput.h"

#ifdef OIS_WIN32_XINPUT_SUPPORT
using namespace OIS;

namespace
{
	typedef DWORD(WINAPI* XInputGetStateFunc)(DWORD, XINPUT_STATE*);
	typedef DWORD(WINAPI* XInputSetStateFunc)(DWORD, XINPUT_VIBRATION*);

	struct XInputLibrary
	{
		HMODULE module;
		XInputGetStateFunc getState;
		XInputSetStateFunc setState;

		XInputLibrary() :
		 module(NULL), getState(NULL), setState(NULL)
		{
			const wchar_t* const names[] = { L"xinput1_4.dll", L"xinput1_3.dll", L"xinput9_1_0.dll" };
			for(size_t i = 0; i < sizeof(names) / sizeof(names[0]) && !module; ++i)
				module = LoadLibraryW(names[i]);
			if(!module)
				return;

			getState = reinterpret_cast<XInputGetStateFunc>(reinterpret_cast<void*>(GetProcAddress(module, "XInputGetState")));
			setState = reinterpret_cast<XInputSetStateFunc>(reinterpret_cast<void*>(GetProcAddress(module, "XInputSetState")));
		}
	};

	const XInputLibrary& xinput()
	{
		// Initialized on first use (thread-safe since C++11). The DLL stays loaded
		// for the lifetime of the process.
		static const XInputLibrary library;
		return library;
	}
}

//--------------------------------------------------------------------------------------------------//
DWORD Win32XInput::getState(DWORD userIndex, XINPUT_STATE* state)
{
	const XInputLibrary& library = xinput();
	return library.getState ? library.getState(userIndex, state) : ERROR_DEVICE_NOT_CONNECTED;
}

//--------------------------------------------------------------------------------------------------//
DWORD Win32XInput::setState(DWORD userIndex, XINPUT_VIBRATION* vibration)
{
	const XInputLibrary& library = xinput();
	return library.setState ? library.setState(userIndex, vibration) : ERROR_DEVICE_NOT_CONNECTED;
}
#endif
