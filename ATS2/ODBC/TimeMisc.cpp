/*
 * Miscellaneous time boolean functions
 *
 * Copyright (c) 2011 Erik H Gawtry
 */


#include <windows.h>
#include <math.h>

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

bool operator ==(TIME_ZONE_INFORMATION &tziA, TIME_ZONE_INFORMATION &tziB)
{
	if( tziA.Bias != tziB.Bias ) return false;
	if( wcscmp(tziA.DaylightName, tziB.DaylightName) ) return false;
	if( wcscmp(tziA.StandardName, tziB.StandardName) ) return false;
	return true;
}

bool operator >(FILETIME &ftA, FILETIME &ftB)
{
	ULARGE_INTEGER	uiA, uiB;

	uiA.LowPart = ftA.dwLowDateTime;
	uiA.HighPart = ftA.dwHighDateTime;

	uiB.LowPart = ftB.dwLowDateTime;
	uiB.HighPart = ftB.dwHighDateTime;

	return ((unsigned __int64)uiA.QuadPart > (unsigned __int64)uiB.QuadPart);
}

bool operator >=(FILETIME &ftA, FILETIME &ftB)
{
	ULARGE_INTEGER	uiA, uiB;

	uiA.LowPart = ftA.dwLowDateTime;
	uiA.HighPart = ftA.dwHighDateTime;

	uiB.LowPart = ftB.dwLowDateTime;
	uiB.HighPart = ftB.dwHighDateTime;

	return ((unsigned __int64)uiA.QuadPart >= (unsigned __int64)uiB.QuadPart);
}

bool operator <=(FILETIME &ftA, FILETIME &ftB)
{
	return ftB >= ftA;
}

bool operator <(FILETIME &ftA, FILETIME &ftB)
{
	return ftB > ftA;
}

FILETIME operator -(FILETIME &ftFrom, FILETIME &ftSub)
{
	FILETIME ftResults;
	ULARGE_INTEGER	ui, uiOff;

	ui.LowPart = ftSub.dwLowDateTime;
	ui.HighPart = ftSub.dwHighDateTime;

	uiOff.LowPart = ftFrom.dwLowDateTime;
	uiOff.HighPart = ftFrom.dwHighDateTime;

	uiOff.QuadPart -= ui.QuadPart;

	ftResults.dwLowDateTime = uiOff.LowPart;
	ftResults.dwHighDateTime = uiOff.HighPart;

	return ftResults;
}

FILETIME operator +(FILETIME &ftFrom, FILETIME &ftSub)
{
	FILETIME ftResults;
	ULARGE_INTEGER	ui, uiOff;

	ui.LowPart = ftSub.dwLowDateTime;
	ui.HighPart = ftSub.dwHighDateTime;

	uiOff.LowPart = ftFrom.dwLowDateTime;
	uiOff.HighPart = ftFrom.dwHighDateTime;

	uiOff.QuadPart += ui.QuadPart;

	ftResults.dwLowDateTime = uiOff.LowPart;
	ftResults.dwHighDateTime = uiOff.HighPart;

	return ftResults;
}

FILETIME operator+(FILETIME ftStart, LONG nSeconds)
{
	static FILETIME ftSecond;
	static bool bSet = false;
	FILETIME ftEnd;

	if( !bSet )
	{
		SYSTEMTIME st;
		GetLocalTime(&st);
		FILETIME ftNow, ftNow1;
		if( st.wSecond == 59 )
			--st.wSecond;
		SystemTimeToFileTime(&st, &ftNow);
		++st.wSecond;
		SystemTimeToFileTime(&st, &ftNow1);
		ftSecond = ftNow1-ftNow;

		bSet = true;
	}

	ftEnd = ftStart + ftSecond*nSeconds;
	return ftEnd;
}

FILETIME operator *(FILETIME &ft, LONGLONG llVar)
{
	FILETIME ftResults;
	ULARGE_INTEGER	ui;

	ui.LowPart = ft.dwLowDateTime;
	ui.HighPart = ft.dwHighDateTime;

	ui.QuadPart *= llVar;

	ftResults.dwLowDateTime = ui.LowPart;
	ftResults.dwHighDateTime = ui.HighPart;

	return ftResults;
}

SYSTEMTIME operator+(SYSTEMTIME &stIn, LONG nSeconds)
{
	FILETIME ftIn;
	SystemTimeToFileTime(&stIn, &ftIn);
	ftIn = ftIn + nSeconds;
	SYSTEMTIME stOut;
	FileTimeToSystemTime(&ftIn, &stOut);
	return stOut;
}

bool operator ==(SYSTEMTIME &stA, SYSTEMTIME &stB)
{
	if( stA.wYear != stB.wYear ) return false;
	if( stA.wMonth != stB.wMonth ) return false;
	if( stA.wDay != stB.wDay ) return false;
	if( stA.wHour != stB.wHour ) return false;
	if( stA.wMinute != stB.wMinute ) return false;
	if( stA.wSecond != stB.wSecond ) return false;
	if( stA.wMilliseconds != stB.wMilliseconds ) return false;

	return true;
}

bool operator !=(SYSTEMTIME &stA, SYSTEMTIME &stB)
{
	return !(stA == stB);
}

bool operator >(SYSTEMTIME &stA, SYSTEMTIME &stB)
{
	FILETIME ftA, ftB;

	SystemTimeToFileTime(&stA, &ftA);
	SystemTimeToFileTime(&stB, &ftB);

	return (ftA > ftB);
}

bool operator >=(SYSTEMTIME &stA, SYSTEMTIME &stB)
{
	FILETIME ftA, ftB;

	SystemTimeToFileTime(&stA, &ftA);
	SystemTimeToFileTime(&stB, &ftB);

	return (ftA >= ftB);
}

bool operator <(SYSTEMTIME &stA, SYSTEMTIME &stB)
{
	FILETIME ftA, ftB;

	SystemTimeToFileTime(&stB, &ftB);
	SystemTimeToFileTime(&stA, &ftA);

	return (ftA < ftB);
}

bool operator <=(SYSTEMTIME &stA, SYSTEMTIME &stB)
{
	FILETIME ftA, ftB;

	SystemTimeToFileTime(&stB, &ftB);
	SystemTimeToFileTime(&stA, &ftA);

	return (ftA <= ftB);
}

