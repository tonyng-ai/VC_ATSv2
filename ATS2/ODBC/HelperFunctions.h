#ifndef STARHELP_H
#define STARHELP_H

//#include "date.h"
//#include "tz.h"
#include "windows.h"
/* Must include the followings if windows.h was used. or else date.h will generate tons compiler errors
*/
#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif
#include <string>
#include <regex>
#include <winnt.h>
#include <sys/timeb.h>
#ifndef __wtypes_h__
#include <wtypes.h>
#endif
#ifndef __WINDEF_
#include <windef.h>
#endif
#ifndef _WINUSER_
#include <winuser.h>
#endif
#ifndef __RPC_H__
#include <rpc.h>
#endif
#include <time.h>


UINT64  _stdcall FileTimeToMillis(const FILETIME& ft);

void  _stdcall MillisToSystemTime(UINT64 millis, SYSTEMTIME* st);

/*
you can convert time_point to a time_t, then use the following function to convert it to a FILETIME

std::time_t t;
t = to_time_t(std::chrono::high_resolution_clock::now());

*/
void  _stdcall UnixTimeToFileTime(time_t t, LPFILETIME pft);

void  _stdcall UnixTimeToSystemTime(time_t t, LPSYSTEMTIME pst);

std::string ltrim2(const std::string& s);

std::string rtrim2(const std::string& s);

std::string trim2(const std::string& s);

unsigned int  _Milliseconds();

long long PerformanceFrequency() noexcept;

long long PerformanceCounter() noexcept;

int getMilliCount();

INT64  _stdcall MSSQLDateTimeToEpoch(double msdatetime);

INT64 _stdcall MCDateTimeToEpoch(double msdatetime);
#endif // STARHELP_H
