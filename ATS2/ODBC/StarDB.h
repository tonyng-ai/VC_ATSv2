#ifndef STARDB_H
#define STARDB_H

#pragma once


#include "date.h"  // must be the first one in the file
#include "tz.h"
using namespace date;

#include "StarODBC.h"
#include "HelperFunctions.h"
using namespace std::chrono;
using namespace std;

thread_local LONGLONG startTick = 0, startBar = 0, frequency = 0, startTrialTime = 0;// , startAllowanceTime = 0;
thread_local ODBC_Class* DB = nullptr;
thread_local std::common_type_t<std::chrono::duration<long long, std::ratio_multiply<std::hecto, std::nano>>, std::chrono::duration<long long, std::ratio_multiply<std::hecto, std::nano>>>  Local2GMTbias{};

int _stdcall CompareSeconds(double DT1, double DT2, int sec);



int __stdcall ToSeconds(double DateTime);
int __stdcall ToMinutes(double DateTime);

double __stdcall DateTimeToMins(double DateTime);

int fast_compare(const char* ptr0, const char* ptr1, int len);



void _stdcall Init_timer();

void __stdcall Start_timer_Tick();
double __stdcall End_timer_Tick();

void __stdcall Start_timer_Bar();
double __stdcall End_timer_Bar();


int __stdcall db2_SetConnection(LPSTR ConnectionStr);
int __stdcall db2_Create();

int __stdcall db2_Destroy();




void __stdcall db2_ExecuteSQL(LPSTR SQL);

void __stdcall SleepSec(int sec);

void __stdcall nm_sleep(int msec);



void __stdcall  db2_GetSymbolID(LPSTR Symbol, int& SymbolID);

void setdb(ODBC_Class& db);


double _stdcall ConvertUTCDateTimeToTimeZone(LPSTR ExchangeName, double MCDateTime, bool isMC = true);

void _stdcall SetLocal2GMTBias();

double _stdcall ConvertLocalDateTimeToTimeZoneUsingLocalBias(LPSTR ExchangeName, double MCDateTime, bool isMC);

#endif // STARDB_H
