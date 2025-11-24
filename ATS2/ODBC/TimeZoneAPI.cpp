/*
 * Time Zone API
 *
 * Copyright (c) 2011 Erik H Gawtry
 * Released under standard GNU license
 *
 *
 * UINT WINAPI TZIEnum(TIME_ZONE_INFORMATION *pTZI, UINT cbTZI);
 * void WINAPI FindTimezoneDate(SYSTEMTIME *pEncoded, UINT wYear, SYSTEMTIME *pOut);
 * void WINAPI AdjustSystemTime(SYSTEMTIME &stIn, TIME_ZONE_INFORMATION &tzi);
 * LONG WINAPI GetAdjustSystemTime(SYSTEMTIME &stIn, TIME_ZONE_INFORMATION &tzi);
 * BOOL WINAPI IsDST(SYSTEMTIME &stIn, TIME_ZONE_INFORMATION &tzi);
 */

#include <windows.h>
#include <tchar.h>
#include <math.h>
#include "TimeZone.h"

///////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Boolean operations for compares

bool operator ==(TIME_ZONE_INFORMATION &tziA, TIME_ZONE_INFORMATION &tziB);
bool operator >(FILETIME &ftA, FILETIME &ftB);
bool operator >=(FILETIME &ftA, FILETIME &ftB);
bool operator <(FILETIME &ftA, FILETIME &ftB);
bool operator <=(FILETIME &ftA, FILETIME &ftB);
FILETIME operator -(FILETIME &ftFrom, FILETIME &ftSub);
FILETIME operator +(FILETIME &ftFrom, FILETIME &ftSub);
FILETIME operator +(FILETIME ftStart, LONG nSeconds);
FILETIME operator *(FILETIME &ft, LONGLONG llVar);
SYSTEMTIME operator +(SYSTEMTIME &stIn, LONG nSeconds);
bool operator ==(SYSTEMTIME &stA, SYSTEMTIME &stB);
bool operator !=(SYSTEMTIME &stA, SYSTEMTIME &stB);
bool operator >(SYSTEMTIME &stA, SYSTEMTIME &stB);
bool operator >=(SYSTEMTIME &stA, SYSTEMTIME &stB);
bool operator <(SYSTEMTIME &stA, SYSTEMTIME &stB);
bool operator <=(SYSTEMTIME &stA, SYSTEMTIME &stB);

#include <string>;

std::string ConvertWCSToMBS(const wchar_t* pstr, long wslen)
{
	int len = ::WideCharToMultiByte(CP_ACP, 0, pstr, wslen, NULL, 0, NULL, NULL);

	std::string dblstr(len, '\0');
	len = ::WideCharToMultiByte(CP_ACP, 0,
		pstr, wslen,
		&dblstr[0], len,
		NULL, NULL);

	return dblstr;
}

std::string ConvertBSTRToMBS(BSTR bstr)
{
	int wslen = ::SysStringLen(bstr);
	return ConvertWCSToMBS((wchar_t*)bstr, wslen);
}

BSTR ConvertMBSToBSTR(const std::string& str)
{
	int wslen = ::MultiByteToWideChar(CP_ACP, 0,
		str.data(), str.length(),
		NULL, 0);

	BSTR wsdata = ::SysAllocStringLen(NULL, wslen);
	::MultiByteToWideChar(CP_ACP, 0,
		str.data(), str.length(),
		wsdata, wslen);
	return wsdata;
}



/*
 * GetAdjustSystemTime
 *
 * Return the Offset in minutes for the timezone
 * Param:
 *		SYSTEMTIME stIn				: Time to check
 *		TIME_ZONE_INFORMATION tzi	: The Time Zone Infomation block
 * Return:
 *		LONG						: Offset in Minutes
 */


LONG WINAPI GetAdjustSystemTime(SYSTEMTIME &stIn, TIME_ZONE_INFORMATION &tzi)
{
	 // Non local and valid?
	if( tzi.Bias != TZI_LOCALTIMEZONE && (labs(tzi.Bias) <= 100*60) )
	{
		 // Check for DST
		if( IsDST(stIn, tzi) )
			 // Return the offset for DST
			return -1*(tzi.Bias+tzi.DaylightBias);
		else
			 // Return the offset for ST
			return -1*(tzi.Bias+tzi.StandardBias);
	}
	return 0;
}

/*
 * IsDST
 *
 * Return the DST setting for the timezone
 * Param:
 *		SYSTEMTIME stIn				: Time to check
 *		TIME_ZONE_INFORMATION tzi	: The Time Zone Infomation block
 * Return:
 *		BOOL						: DST setting for the passed time
 */


BOOL WINAPI IsDST(SYSTEMTIME &stIn, TIME_ZONE_INFORMATION &tzi)
{
	 // Non local and valid?
	if( tzi.Bias != TZI_LOCALTIMEZONE && (labs(tzi.Bias) <= 100*60) )
	{
		 // Convert to usable SYSTEMTIMEs
		SYSTEMTIME sttzd, sttzs;
		FindTimezoneDate(&tzi.DaylightDate, stIn.wYear, &sttzd);
		FindTimezoneDate(&tzi.StandardDate, stIn.wYear, &sttzs);

		 // Down Under?
		if( sttzs < sttzd )
		{
			 // DST is backwards
			if( stIn < sttzs || stIn >= sttzd )
			{
				return true;
			}
		}
		else if( stIn < sttzs && stIn >= sttzd )
		{
			return true;
		}
	}
	return false;
}

/*
 * AdjustSystemTime
 *
 * Return the updated SYSTEMTIME for the timezone
 * Param:
 *		SYSTEMTIME stIn				: Time to modify
 *		TIME_ZONE_INFORMATION tzi	: The Time Zone Infomation block
 * Return:
 *		Updated stIn
 */


void WINAPI AdjustSystemTime(SYSTEMTIME &stIn, TIME_ZONE_INFORMATION &tzi)
{
	 // Non-Local?
	if( tzi.Bias != TZI_LOCALTIMEZONE )
	{
		 // Adjust the time
		stIn = stIn + 60*GetAdjustSystemTime(stIn, tzi);
	}
}

 // MS defined array for the registry
typedef struct tagTZREG {
    LONG Bias;
    LONG StandardBias;
    LONG DaylightBias;
    SYSTEMTIME StandardDate;
    SYSTEMTIME DaylightDate;
} TZREG;

/*
 * TZIEnum
 *
 * Get the list of TimeZones
 * Param:
 *		TIME_ZONE_INFORMATION pTZI	: The Time Zone Infomation array
 *		UINT cbTZI					: Size of Array to fill
 * Return:
 *		UINT						: Count of TZI structures enumerated
 *		The structures will be filled in in the TZI array
 */


UINT WINAPI TZIEnum(TIME_ZONE_INFORMATION *pTZI, UINT cbTZI)
{
	HKEY hKey;

	 // Open the registry key where MS hides the Time Zones
	if( RegOpenKeyEx(HKEY_LOCAL_MACHINE, _T("SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Time Zones"), 0, KEY_READ, &hKey) == ERROR_SUCCESS )
	{
		 // Get the number of time zones
		DWORD dwKeyCount;
#define MAX_KEY_LENGTH 255
#define MAX_VALUE_NAME 16383
		if( RegQueryInfoKey(hKey, NULL, NULL, NULL, &dwKeyCount, NULL, NULL, NULL, NULL, NULL, NULL, NULL) == ERROR_SUCCESS )
		{
			TCHAR    achKey[MAX_KEY_LENGTH];
			 // Empty?
			if( cbTZI == 0 )
			{
				RegCloseKey(hKey);
				return (UINT)dwKeyCount;
			}
			 // Limit to what is available
			if( cbTZI > (UINT)dwKeyCount ) 
				cbTZI = (UINT)dwKeyCount;

			 // Fill in the Standard Names
			for( UINT iIndex = 0; iIndex < cbTZI; ++iIndex )
			{
				DWORD dwLen = _countof(pTZI[0].StandardName);
				RegEnumKeyEx(hKey, iIndex, const_cast<char *>(ConvertWCSToMBS(pTZI[iIndex].StandardName, dwLen).c_str()), &dwLen, NULL, NULL, NULL, NULL);
			}

			 // Loop through the list using the standard names
			TZREG	tzr;
			for(UINT i = 0; i < cbTZI; ++i)
			{
				HKEY hKeyItem;
				DWORD dwLen = _countof(pTZI[0].StandardName);
				 // Open the TZREG structure
				if( RegOpenKeyEx(hKey, const_cast<char *>(ConvertWCSToMBS(pTZI[i].StandardName, dwLen).c_str()), 0, KEY_READ, &hKeyItem) == ERROR_SUCCESS )
				{
					 // Get the TZREG structure
					DWORD dwLen = sizeof(pTZI[0].DaylightName);
					DWORD dwType = REG_SZ;
					RegQueryValueEx(hKeyItem, _T("Dlt"), NULL, &dwType, (LPBYTE)pTZI[i].DaylightName, &dwLen);
					dwLen = sizeof(TZREG);
					dwType = REG_BINARY;
					RegQueryValueEx(hKeyItem, _T("TZI"), NULL, &dwType, (LPBYTE)&tzr, &dwLen);

					 // Copy the TZREG to the TZI
					pTZI[i].Bias = tzr.Bias;
					pTZI[i].DaylightBias = tzr.DaylightBias;
					pTZI[i].DaylightDate = tzr.DaylightDate;
					pTZI[i].StandardBias = tzr.StandardBias;
					pTZI[i].StandardDate = tzr.StandardDate;

					 // Close the item
					RegCloseKey(hKeyItem);
				}
			}
		}
		 // Close the registry
		RegCloseKey(hKey);
	}
	else
		return 0;

	 // Return the count
	return cbTZI;
}

 // Standard DoW calculation
static
int dayofweek(int y, int m, int d) /* 0 = Sunday / int y, m, d; / 1 <= m <= 12, y > 1752 or so */ 
{ 
	static int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4}; 
	y -= m < 3; 
	if( m > 1 ) --m;
	return (y + y/4 - y/100 + y/400 + t[m%12] + d) % 7; 
}

/*
 * FindTimezoneDate
 *
 * Decode the encoded SYSTEMTIME
 * Param:
 *		SYSTEMTIME *pEncoded		: The encoded SYSTEMTIME 
 *		UINT wYear					: Year to work with
 *		SYSTEMTIME *pOUT			: The decoded SYSTEMTIME 
 * Return:
 *		None
 */


void WINAPI FindTimezoneDate(SYSTEMTIME *pEncoded, UINT wYear, SYSTEMTIME *pOut)
{
	 // check for idiots
	if( pEncoded == NULL || pOut == NULL ) return;

	SYSTEMTIME	st;

	ZeroMemory(&st, sizeof(SYSTEMTIME));
	 // NULL month?  If so then there is no decode
	if( pEncoded->wMonth != 0 ) 
	{
		st.wMonth = pEncoded->wMonth;
		st.wDay = 1;
		st.wYear = wYear;
		st.wHour = pEncoded->wHour;
		 // Get the Day of Week for the first day of the month
		int wDayOfWeek = dayofweek(st.wYear, st.wMonth, st.wDay);
		 // Get the week offset
		int wWeekOfMonth = pEncoded->wDay;
		int wDay = 1;

		 // First part of the week?
		if( wDayOfWeek <= pEncoded->wDayOfWeek )
		{
			 // Figure out the day of the month
			wDay = 1+((wWeekOfMonth-1)*7+(pEncoded->wDayOfWeek-wDayOfWeek));
		}
		else
		{
			 // Figure out the day of the month
			wDay = 1+(wWeekOfMonth*7-(wDayOfWeek-pEncoded->wDayOfWeek));
		}

		 // Oops, too long
		if( wWeekOfMonth == 5 )
		{
			 // Fix
			while( wDay > 31 ) wDay -= 7;
		}

		 // Fill in misc
		st.wDay = wDay;
		st.wDayOfWeek = pEncoded->wDayOfWeek;
	}
	 // Copy it to the user
	*pOut = st;
}


