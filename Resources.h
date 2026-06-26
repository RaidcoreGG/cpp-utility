///----------------------------------------------------------------------------------------------------
/// Copyright (c) Raidcore.GG - All rights reserved.
///
/// Name         :  Resources.h
/// Description  :  Contains a variety of utility for embedded resources.
/// Authors      :  K. Bieniek
///----------------------------------------------------------------------------------------------------

#pragma once

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <windows.h>

///----------------------------------------------------------------------------------------------------
/// Resources Namespace
///----------------------------------------------------------------------------------------------------
namespace Resources
{
	///----------------------------------------------------------------------------------------------------
	/// Get:
	/// 	Returns true on success and writes aOutLockedResource and aOutResourceSize.
	///----------------------------------------------------------------------------------------------------
	inline bool Get(
		HMODULE aModule,
		LPCSTR  aResourceName,
		LPCSTR  aResourceType,
		LPVOID* aOutLockedResource,
		DWORD*  aOutResourceSize
	)
	{
		HRSRC hRes = FindResourceA(aModule, aResourceName, aResourceType);
		if (!hRes)
		{
			return false;
		}

		HGLOBAL hLRes = LoadResource(aModule, hRes);
		if (!hLRes)
		{
			return false;
		}

		LPVOID pLRes = LockResource(hLRes);
		if (!pLRes)
		{
			return false;
		}

		DWORD dwResSz = SizeofResource(aModule, hRes);
		if (!dwResSz)
		{
			return false;
		}

		*aOutLockedResource = pLRes;
		*aOutResourceSize = dwResSz;

		return true;
	}

	///----------------------------------------------------------------------------------------------------
	/// Unpack:
	/// 	Returns true if the resource was written to disk.
	///----------------------------------------------------------------------------------------------------
	inline bool Unpack(
		HMODULE               aModule,
		std::filesystem::path aPath,
		uint32_t              aResourceID,
		std::string           aResourceType,
		bool                  aIsBinary = false
	)
	{
		LPVOID res{}; DWORD sz{};
		Resources::Get(aModule, MAKEINTRESOURCE(aResourceID), aResourceType.c_str(), &res, &sz);

		try
		{
			if (std::filesystem::exists(aPath))
			{
				std::filesystem::remove(aPath);
			}

			std::ofstream file(aPath, aIsBinary ? std::ios::binary : 0);
			file.write((const char*)res, sz);
			file.close();
		}
		catch (...)
		{
			return false;
		}

		return true;
	}
}
