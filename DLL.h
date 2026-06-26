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
