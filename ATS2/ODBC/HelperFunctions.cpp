#pragma once
#include "HelperFunctions.h"



UINT64  _stdcall FileTimeToMillis(const FILETIME& ft)
{
    ULARGE_INTEGER uli;
    uli.LowPart = ft.dwLowDateTime; // could use memcpy here!
    uli.HighPart = ft.dwHighDateTime;

    return static_cast<UINT64>(uli.QuadPart / 10000);
}

void  _stdcall MillisToSystemTime(UINT64 millis, SYSTEMTIME* st)
{
    UINT64 multiplier = 10000;
    UINT64 t = multiplier * millis;

    ULARGE_INTEGER li;
    li.QuadPart = t;
    // NOTE, DON'T have to do this any longer because we're putting
    // in the 64bit UINT directly
    //li.LowPart = static_cast<DWORD>(t & 0xFFFFFFFF);
    //li.HighPart = static_cast<DWORD>(t >> 32);

    FILETIME ft;
    ft.dwLowDateTime = li.LowPart;
    ft.dwHighDateTime = li.HighPart;

    ::FileTimeToSystemTime(&ft, st);
}

void  _stdcall UnixTimeToFileTime(time_t t, LPFILETIME pft)
{
    // Note that LONGLONG is a 64-bit value
    LONGLONG ll;

    /*The problem is the use of the Int32x32To64 function, because it truncates its arguments to 32 - bits each.
    If the unix time exceeds 32 bits(as it happens for the dates after the year 2038), it produces an incorrect result.
    To correct the problem, use 64 - bit multiplication instead of the Int32x32To64 function :
    */
    //ll = Int32x32To64(t, 10000000) + 116444736000000000;
    ll = t * 10000000I64 + 116444736000000000I64;
    pft->dwLowDateTime = (DWORD)ll;
    pft->dwHighDateTime = ll >> 32;
}


void  _stdcall UnixTimeToSystemTime(time_t t, LPSYSTEMTIME pst)
{
    FILETIME ft;

    UnixTimeToFileTime(t, &ft);
    FileTimeToSystemTime(&ft, pst);
}


std::string ltrim2(const std::string& s) {
    return std::regex_replace(s, std::regex("^\\s+"), std::string(""));
}

std::string rtrim2(const std::string& s) {
    return std::regex_replace(s, std::regex("\\s+$"), std::string(""));
}

std::string trim2(const std::string& s) {
    return ltrim2(rtrim2(s));
}

unsigned int  _Milliseconds()
{
    SYSTEMTIME time;
    GetSystemTime(&time);
    unsigned int millis = (time.wHour * 3600000) + (time.wMinute * 60000) + (time.wSecond * 1000) + time.wMilliseconds;
    return millis;
}



long long PerformanceFrequency() noexcept
{
    LARGE_INTEGER li;
    ::QueryPerformanceFrequency(&li);
    return li.QuadPart;
}

long long PerformanceCounter() noexcept
{
    LARGE_INTEGER li;
    ::QueryPerformanceCounter(&li);
    return li.QuadPart;
}

int getMilliCount() {
    timeb tb;
    ftime(&tb);
    int nCount = tb.millitm + (tb.time & 0xfffff) * 1000;
    return nCount;
}

LONGLONG _stdcall MSSQLDateTimeToEpoch(double msdatetime) {
    return long long(floor(long double(msdatetime - 25567) * 86400000));
}

LONGLONG _stdcall MCDateTimeToEpoch(double msdatetime) {
    return long long(floor(long double(msdatetime - 25569) * 86400000));

}
