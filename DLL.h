///----------------------------------------------------------------------------------------------------
/// Copyright (c) Raidcore.GG - All rights reserved.
///
/// Name         :  DLL.h
/// Description  :  Contains functions for DLLs.
/// Authors      :  K. Bieniek
///----------------------------------------------------------------------------------------------------

#pragma once

#include <windows.h>

///----------------------------------------------------------------------------------------------------
/// GetCurrentModule:
/// 	Returns the module handle of the current module.
///----------------------------------------------------------------------------------------------------
inline HMODULE GetCurrentModule()
{
	HMODULE h = nullptr;
	GetModuleHandleExA(
		GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
		(LPCSTR)&GetCurrentModule,
		&h
	);
	return h;
}

///----------------------------------------------------------------------------------------------------
/// DLL Namespace
///----------------------------------------------------------------------------------------------------
namespace DLL
{
	///----------------------------------------------------------------------------------------------------
	/// FindFunction:
	/// 	Returns true if the function was found and writes it to aFunction.
	///----------------------------------------------------------------------------------------------------
	inline bool FindFunction(HMODULE aModule, LPVOID aFunction, LPCSTR aName)
	{
		FARPROC* fp = (FARPROC*)aFunction;
		*fp = aModule ? GetProcAddress(aModule, aName) : 0;
		return (*fp != 0);
	}
}
