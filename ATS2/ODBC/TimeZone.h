/*
 * Time Zone API Header File
 *
 * Copyright (c) 2011 Erik H Gawtry
 */

#ifndef _TIMEZONE_API
#define _TIMEZONE_API

#ifdef __cplusplus
extern "C"
{
#endif // __cplusplus

 // Local Time Zone
 // Defined so that NO TIME ZONE is a valid setting for the Bias.

#define	TZI_LOCALTIMEZONE	(3600L*200L)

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


struct TIME_ZONE_INFO
{
	ULONG Bias;
	ULONG StandardBias;
	ULONG DaylightBias;
	SYSTEMTIME StandardDate;
	SYSTEMTIME DaylightDate;
	TCHAR    StandardName[255];   // buffer for subkey name

};
void TimeZoneInfoToDynTimeZoneInformation(DYNAMIC_TIME_ZONE_INFORMATION&
	TimeZoneInfo1, const TIME_ZONE_INFO& TimeZoneInfo2)
{
	TimeZoneInfo1.Bias = TimeZoneInfo2.Bias;
	TimeZoneInfo1.DaylightBias = TimeZoneInfo2.DaylightBias;
	TimeZoneInfo1.DaylightDate = TimeZoneInfo2.DaylightDate;
	TimeZoneInfo1.StandardBias = TimeZoneInfo2.StandardBias;
	TimeZoneInfo1.StandardDate = TimeZoneInfo2.StandardDate;
}



void TimeZoneInfoToTimeZoneInformation(TIME_ZONE_INFORMATION&
	TimeZoneInfo1, const TIME_ZONE_INFO& TimeZoneInfo2)
{
	TimeZoneInfo1.Bias = TimeZoneInfo2.Bias;
	TimeZoneInfo1.DaylightBias = TimeZoneInfo2.DaylightBias;
	TimeZoneInfo1.DaylightDate = TimeZoneInfo2.DaylightDate;
	TimeZoneInfo1.StandardBias = TimeZoneInfo2.StandardBias;
	TimeZoneInfo1.StandardDate = TimeZoneInfo2.StandardDate;
}
UINT WINAPI TZIEnum(TIME_ZONE_INFORMATION *pTZI, UINT cbTZI);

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

void WINAPI FindTimezoneDate(SYSTEMTIME *pEncoded, UINT wYear, SYSTEMTIME *pOut);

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

void WINAPI AdjustSystemTime(SYSTEMTIME &stIn, TIME_ZONE_INFORMATION &tzi);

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

LONG WINAPI GetAdjustSystemTime(SYSTEMTIME &stIn, TIME_ZONE_INFORMATION &tzi);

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

BOOL WINAPI IsDST(SYSTEMTIME &stIn, TIME_ZONE_INFORMATION &tzi);

#ifdef __cplusplus
};	// extern "C"
#endif // __cplusplus

#endif // _TIMEZONE_API
