///----------------------------------------------------------------------------------------------------
/// Copyright (c) Raidcore.GG - All rights reserved.
///
/// Name         :  Strings.h
/// Description  :  Contains a variety of string utility.
/// Authors      :  K. Bieniek
///----------------------------------------------------------------------------------------------------

#pragma once

#if __cplusplus >= 202002L
#include <format>
#endif

#include <algorithm>
#include <cctype>
#include <cstdarg>
#include <cstdio>
#include <string>
#include <vector>
#include <windows.h>

///----------------------------------------------------------------------------------------------------
/// String Namespace
///----------------------------------------------------------------------------------------------------
namespace String
{
#ifndef MAX_STRING_FORMAT_LENGTH
#define MAX_STRING_FORMAT_LENGTH 4096
#endif

	///----------------------------------------------------------------------------------------------------
	/// Replace:
	/// 	Replaces a given sequence from a string and returns the new string.
	///----------------------------------------------------------------------------------------------------
	inline std::string Replace(const std::string& aString, const std::string& aOld, const std::string& aNew, size_t aPosition = 0)
	{
		std::string retStr = aString;
		if (aOld.empty())
		{
			return retStr;
		}

		size_t pos = aPosition;
		while ((pos = retStr.find(aOld, pos)) != std::string::npos)
		{
			retStr.replace(pos, aOld.length(), aNew);
			pos += aNew.length();
		}

		return retStr;
	}

	///----------------------------------------------------------------------------------------------------
	/// Contains:
	/// 	Returns true if the string contains a given substring.
	///----------------------------------------------------------------------------------------------------
	inline bool Contains(const std::string& aString, const std::string& aStringFind)
	{
		return aString.find(aStringFind) != std::string::npos;
	}

	///----------------------------------------------------------------------------------------------------
	/// Split:
	/// 	Splits a string into parts.
	///----------------------------------------------------------------------------------------------------
	inline std::vector<std::string> Split(const std::string& aString, const std::string& aDelimiter, bool aKeepDelimiters = false)
	{
		std::vector<std::string> parts;

		size_t pos = aString.find(aDelimiter);
		size_t initialPos = 0;

		while (pos != std::string::npos)
		{
			parts.push_back(aString.substr(initialPos, pos - initialPos));
			if (aKeepDelimiters)
			{
				parts.push_back(aDelimiter);
			}
			initialPos = pos + aDelimiter.length();

			pos = aString.find(aDelimiter, initialPos);
		}

		parts.push_back(aString.substr(initialPos, aString.length() - initialPos));

		return parts;
	}

	///----------------------------------------------------------------------------------------------------
	/// StartsWith:
	/// 	Returns true if a string starts with a given sequence.
	///----------------------------------------------------------------------------------------------------
	inline bool StartsWith(std::string aString, const std::string& aStringFind)
	{
		aString = aString.substr(0, aStringFind.length());

		if (aString == aStringFind)
		{
			return true;
		}

		return false;
	}

	///----------------------------------------------------------------------------------------------------
	/// EndsWith:
	/// 	Returns true if a string ends with a given sequence.
	///----------------------------------------------------------------------------------------------------
	inline bool EndsWith(std::string aString, const std::string& aStringFind)
	{
		if (aStringFind.length() > aString.length())
		{
			return false;
		}

		aString = aString.substr(aString.length() - aStringFind.length(), aStringFind.length());

		if (aString == aStringFind)
		{
			return true;
		}

		return false;
	}

	///----------------------------------------------------------------------------------------------------
	/// Format:
	/// 	Returns a string in printf-style format.
	///----------------------------------------------------------------------------------------------------
#if __cplusplus >= 202002L
	[[deprecated]]
#endif
	inline std::string Format(std::string aFmt, ...)
	{
		va_list args;
		va_start(args, aFmt);
		char buffer[MAX_STRING_FORMAT_LENGTH];
		vsprintf_s(buffer, MAX_STRING_FORMAT_LENGTH - 1, aFmt.c_str(), args);
		va_end(args);

		return buffer;
	}

	///----------------------------------------------------------------------------------------------------
	/// FormatByteSize:
	/// 	Formats a given size of bytes to a display string.
	///----------------------------------------------------------------------------------------------------
	inline std::string FormatByteSize(size_t aSize)
	{
		const char* sizes[] = { "Bytes", "KB", "MB", "GB" };
		float sz = (float)aSize;
		int order = 0;

		while (sz >= 1024 && order < 3)
		{
			order++;
			sz /= 1024;
		}

#if __cplusplus >= 202002L
		return std::format("{:.2f} {}", sz, sizes[order]);
#else
		return Format("%.2f %s", sz, sizes[order]);
#endif
	}

	///----------------------------------------------------------------------------------------------------
	/// FormatNumber:
	/// 	Formats a number display string.
	///----------------------------------------------------------------------------------------------------
	inline std::string FormatNumber(int aNumber, char aSeparator)
	{
		std::string out;

		char buff[400]{};
		char* p = &buff[0];

		while (aNumber >= 1000)
		{
			if (!out.empty())
			{
				out = aSeparator + out;
			}

			int digits = aNumber % 1000; // get remainder

			snprintf(p, 400, "%03d", digits); // print string padded with zeroes

			out = p + out;

			aNumber /= 1000;
		}

		if (!out.empty())
		{
			out = aSeparator + out;
		}

		out = std::to_string(aNumber) + out;

		return out;
	}

	///----------------------------------------------------------------------------------------------------
	/// FormatNumberDenominated:
	/// 	Formats a number display string with a denomination.
	///----------------------------------------------------------------------------------------------------
	inline std::string FormatNumberDenominated(float aNumber)
	{
#if __cplusplus >= 202002L
		if (aNumber >= 1'000'000'000.0f)
		{
			return std::format("{:.1f}B", aNumber / 1'000'000'000.0f);
		}
		else if (aNumber >= 1'000'000.0f)
		{
			return std::format("{:.1f}M", aNumber / 1'000'000.0f);
		}
		else if (aNumber >= 1'000.0f)
		{
			return std::format("{:.1f}K", aNumber / 1'000.0f);
		}

		return std::format("{:.0f}", aNumber);
#else
		if (aNumber >= 1'000'000'000.0f)
		{
			return String::Format("%.1fB", aNumber / 1'000'000'000.0f);
		}
		else if (aNumber >= 1'000'000.0f)
		{
			return String::Format("%.1fM", aNumber / 1'000'000.0f);
		}
		else if (aNumber >= 1'000.0f)
		{
			return String::Format("%.1fK", aNumber / 1'000.0f);
		}

		return String::Format("%.0f", aNumber);
#endif
	}

	///----------------------------------------------------------------------------------------------------
	/// Normalize:
	/// 	Returns a normalized string.
	///----------------------------------------------------------------------------------------------------
	inline std::string Normalize(const std::string& aString)
	{
		std::string ret;

		for (size_t i = 0; i < aString.length(); i++)
		{
			// alphanumeric
			if ((aString[i] >= 48 && aString[i] <= 57) ||
				(aString[i] >= 65 && aString[i] <= 90) ||
				(aString[i] >= 97 && aString[i] <= 122))
			{
				ret += aString[i];
			}
			else if (aString[i] == 32)
			{
				ret.append("_");
			}
		}

		return ret;
	}

	///----------------------------------------------------------------------------------------------------
	/// ToLower:
	/// 	Returns a lowercase version of the passed string.
	///----------------------------------------------------------------------------------------------------
	inline std::string ToLower(std::string aString)
	{
		std::transform(aString.begin(), aString.end(), aString.begin(), ::tolower);
		return aString;
	}

	///----------------------------------------------------------------------------------------------------
	/// ToUpper:
	/// 	Returns a uppercase version of the passed string.
	///----------------------------------------------------------------------------------------------------
	inline std::string ToUpper(std::string aString)
	{
		std::transform(aString.begin(), aString.end(), aString.begin(), ::toupper);
		return aString;
	}

	///----------------------------------------------------------------------------------------------------
	/// ToString:
	/// 	Converts a wstring into a string.
	///----------------------------------------------------------------------------------------------------
	inline std::string ToString(const std::wstring& aWstring, UINT aCodePage = CP_UTF8)
	{
		if (aWstring.empty())
		{
			return std::string();
		}

		int sz = WideCharToMultiByte(aCodePage, 0, &aWstring[0], (int)aWstring.length(), 0, 0, 0, 0);
		std::string str(sz, 0);
		WideCharToMultiByte(aCodePage, 0, &aWstring[0], (int)aWstring.length(), &str[0], sz, 0, 0);
		return str;
	}

	///----------------------------------------------------------------------------------------------------
	/// ToWString:
	/// 	Converts a string into a wstring.
	///----------------------------------------------------------------------------------------------------
	inline std::wstring ToWString(const std::string& aString, UINT aCodePage = CP_UTF8)
	{
		if (aString.empty())
		{
			return std::wstring();
		}

		int sz = MultiByteToWideChar(aCodePage, 0, aString.c_str(), (int)aString.length(), 0, 0);
		std::wstring str(sz, 0);
		MultiByteToWideChar(aCodePage, 0, aString.c_str(), (int)aString.length(), &str[0], (int)str.length());
		return str;
	}

	///----------------------------------------------------------------------------------------------------
	/// ConvertMBToUTF8:
	/// 	Converts a multibyte string to UTF-8.
	///----------------------------------------------------------------------------------------------------
	inline std::string ConvertMBToUTF8(std::string aString)
	{
		char* utf8Str = nullptr;

		int wideCharCount = MultiByteToWideChar(CP_ACP, 0, aString.c_str(), -1, NULL, 0);
		if (wideCharCount > 0)
		{
			wchar_t* wideCharBuff = new wchar_t[wideCharCount];
			MultiByteToWideChar(CP_ACP, 0, aString.c_str(), -1, wideCharBuff, wideCharCount);

			int utf8Count = WideCharToMultiByte(CP_UTF8, 0, wideCharBuff, -1, NULL, 0, NULL, NULL);
			if (utf8Count > 0)
			{
				utf8Str = new char[utf8Count];
				WideCharToMultiByte(CP_UTF8, 0, wideCharBuff, -1, utf8Str, utf8Count, NULL, NULL);
			}

			delete[] wideCharBuff;
		}

		return std::string(utf8Str ? utf8Str : "");
	}
}
