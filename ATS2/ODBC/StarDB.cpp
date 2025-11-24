/*
Special Note: Tradestation/MC depends on the number of data series for running "once begain" and OnCreate/OnDestroy events.
i.e. 3 dataseries will run the aboves 3 times. So that there is specail management code with all OnCreate/OnDestroy code for making sure only
that it will be run once.
*/

//DON't Move these code ever or linking error
//#include "date.h"  // must be the first one in the file
//#include "tz.h"
//using namespace date;
//
//
//
//
//#include "StarODBC.h"
//#include "ShareDataSegment.h"
//
//#include "HelperFunctions.h"
//
//
////#include "date.h"
////#include "tz.h"
////using namespace date;
////using namespace std::chrono;
//
////#include <sql.h>
////#include <sqltypes.h>
////#include <sqlext.h>
////#include <string>
////#include <stdio.h>
////#include <algorithm>
////#include <iomanip> 
//
///*
////For Logging
//#define _ELPP_STL_LOGGING
//#define _ELPP_THREAD_SAFE
//#include "easylogging++.h"
//_INITIALIZE_EASYLOGGINGPP
////
//*/
//
//using namespace std::chrono;
//using namespace std;
//
//BOOL APIENTRY DllMain(HANDLE hModule,
//	DWORD  ul_reason_for_call,
//	LPVOID lpReserved)
//{
//	return TRUE;
//}

#include "HelperFunctions.h"

#include "StarDB.h"
int _stdcall CompareSeconds(double DT1, double DT2, int sec)
{
	double interal1, interal2, frac1, frac2;
	frac1 = modf(DT1, &interal1);
	frac1 = round(frac1 * .86400 * 100000);
	frac2 = modf(DT2, &interal2);
	frac2 = round(frac2 * .86400 * 100000);
	auto DiffDay = int(abs(interal1 - interal2));


	//	DebugOut() << interal1 << " - " << interal2 << " = " << interal1 - interal2;
	//	DebugOut() << frac1 << " - " << frac2 << " = " << frac1 - frac2;
	if (DiffDay == 0) {
		auto DiffFrac = int(abs(frac1 - frac2));
		//		DebugOut() << DiffFrac << " > " << sec;
		if (DiffFrac > sec)
			return 0;
		else
			return 1;
	}
	else if (DiffDay == 1) {
		if (frac1 < frac2) {// frac 2 is before 24:00:00 or 
			auto Befor24 = (86400 - int(frac2)) + int(frac1);
			if (Befor24 > sec)
				return 0;
			else
				return 1;
		}
		else if (frac1 > frac2) {
			auto Befor24 = (86400 - int(frac1)) + int(frac2);
			if (Befor24 > sec)
				return 0;
			else
				return 1;
		}
		else
			return 1;
	}
	else
		return 0;

}



int __stdcall ToSeconds(double DateTime)
{
	//double OneSec = 1 / .86400;
	double interal;
	double frac = modf(DateTime, &interal);
	frac = round(frac * .864000 * 100000);
	return  int(frac);
}
int __stdcall ToMinutes(double DateTime)
{
	//double OneSec = 1 / .86400;
	double interal;
	double frac = modf(DateTime, &interal);
	int Sec = int(round(frac * .864000 * 100000));
	return  Sec / 60;

}

double __stdcall DateTimeToMins(double DateTime)
{
	//double OneSec = 1 / .86400;
	double interal;
	double frac = modf(DateTime, &interal);
	int Sec = int(round(frac * .864000 * 100000));
	return interal + (double(Sec) / 60) / 10000;

}

int fast_compare(const char* ptr0, const char* ptr1, int len) {
	int fast = len / sizeof(size_t) + 1;
	int offset = (fast - 1) * sizeof(size_t);
	int current_block = 0;

	if (len <= sizeof(size_t)) { fast = 0; }


	size_t* lptr0 = (size_t*)ptr0;
	size_t* lptr1 = (size_t*)ptr1;

	while (current_block < fast) {
		if ((lptr0[current_block] ^ lptr1[current_block])) {
			int pos;
			for (pos = current_block * sizeof(size_t); pos < len; ++pos) {
				if ((ptr0[pos] ^ ptr1[pos]) || (ptr0[pos] == 0) || (ptr1[pos] == 0)) {
					return  (int)((unsigned char)ptr0[pos] - (unsigned char)ptr1[pos]);
				}
			}
		}

		++current_block;
	}

	while (len > offset) {
		if ((ptr0[offset] ^ ptr1[offset])) {
			return (int)((unsigned char)ptr0[offset] - (unsigned char)ptr1[offset]);
		}
		++offset;
	}


	return 0;
}


//thread_local LONGLONG startTick = 0, startBar = 0, frequency = 0, startTrialTime = 0;// , startAllowanceTime = 0;

void _stdcall Init_timer()
{
	frequency = PerformanceFrequency();
}

void __stdcall Start_timer_Tick()
{
	startTick = PerformanceCounter();
}
double __stdcall End_timer_Tick()
{
	return ((PerformanceCounter() - startTick) * 1000.0) / frequency;
}

void __stdcall Start_timer_Bar()
{
	startBar = PerformanceCounter();
}
double __stdcall End_timer_Bar()
{
	return ((PerformanceCounter() - startBar) * 1000.0) / frequency;
}



int __stdcall db2_SetConnection(LPSTR ConnectionStr)
{

	//ODBC_Class * DB = (ODBC_Class *)(__int64)pELObjOut->Properties->ItemsByInteger[1];
	DebugOut() << "db2_SetConnection=" << DB;
	if (DB != nullptr)
	{

		//				if (DB->oRc == SQL_SUCCESS || DB->oRc == SQL_SUCCESS_WITH_INFO) {
		if (DB->oConnHnd != NULL)
		{
			SQLCHAR retconstring[1025];
			//string connection_string("Driver={SQL Server Native Client 10.0};Server=127.0.0.1;Database = Fund2; Uid=sa;Pwd=Fund1178Fund; MARS_Connection = yes;");
			string connection_string(ConnectionStr);
			DebugOut() << connection_string;
			DB->oRc = SQLDriverConnect(DB->oConnHnd,
				NULL,
				(SQLCHAR*)connection_string.c_str(),
				SQL_NTS,
				retconstring,
				1025,
				NULL,
				SQL_DRIVER_NOPROMPT);
			SQLSMALLINT i = 21;
			auto rc = SQLGetConnectAttr(DB->oConnHnd, SQL_COPT_SS_CONNECT_RETRY_COUNT, &i, SQL_IS_INTEGER, NULL);
			rc = SQLGetConnectAttr(DB->oConnHnd, SQL_COPT_SS_CONNECT_RETRY_INTERVAL, &i, SQL_IS_INTEGER, NULL);

			if (DB->oRc == SQL_SUCCESS || DB->oRc == SQL_SUCCESS_WITH_INFO) {
				DebugOut() << "SQLDriverConnect SUCCESS_WITH_INFO";
				DB->oRc = SQLAllocHandle(SQL_HANDLE_STMT, DB->oConnHnd, &(DB->oStmtHnd));
				if (DB->oRc == SQL_SUCCESS || DB->oRc == SQL_SUCCESS_WITH_INFO) {
					DebugOut() << "SQL_HANDLE_STMT Handle created SUCCESS";
					return 1;
				}
				else {
					DebugOut() << "SQL_HANDLE_STMT Handle Not created";
					DB->oCHECK_HANDLE(SQL_HANDLE_DBC, DB->oStmtHnd, DB->oRc, __LINE__, __FUNCTION__);
					return -1;
				}
			}
			else
			{
				DebugOut() << "SQLDriverConnect Failed";
				DB->oCHECK_HANDLE(SQL_HANDLE_DBC, DB->oConnHnd, DB->oRc, __LINE__, __FUNCTION__);
				return -1;
			}
		}
		return -1;
	}
	//			}
	return 0;
}
int __stdcall db2_Create()
{

	DB = new ODBC_Class();
	return 0;

}

int __stdcall db2_Create_bias()
{

	DB = new ODBC_Class();
	SetLocal2GMTBias();
	return 0;

}


int __stdcall db2_Destroy()
{
	delete DB;
	return 0;
}

void __stdcall db2_ExecuteSQL(LPSTR SQL)
{
	//ODBC_Class * DB = (ODBC_Class *)(__int64)pELObjOut->Properties->ItemsByInteger[1];
	//DebugOut() << "DB=" << DB;
	BEGIN_
	DB->oRc = SQL_SUCCESS;
	if (DB->oConnHnd != NULL)
	{
		string SQLStr(SQL);
		DB->oRc = SQLExecDirect(DB->oStmtHnd, (SQLCHAR*)SQLStr.c_str(), SQL_NTS);
		DB->oCHECK_HANDLE(SQL_HANDLE_STMT, DB->oStmtHnd, DB->oRc, __LINE__, __FUNCTION__);
		DebugOut() << SQLStr;
	}
	END_
}

void __stdcall SleepSec(int sec) {
	for (int y = 0; y < sec; y++) {
		for (int i = 0; i < 10; i++)
		{
			Sleep(100);
			Sleep(0);
			YieldProcessor(/*no op*/);
		}
	}
}

void __stdcall nm_sleep(int msec) {
	Sleep(msec);
}

void __stdcall  db2_GetSymbolID(LPSTR Symbol, int& SymbolID)
{
	if (DB != nullptr)
	{
		DB->GetSymbolID(Symbol, SymbolID);
	}
}

void setdb(ODBC_Class& db) {
	DB = &db;
	SetLocal2GMTBias();

	DB->isTestMode = true;
	//pLocal2GMTbias = DB->oLocal2GMTbias;
}

double _stdcall ConvertUTCDateTimeToTimeZone(LPSTR ExchangeName, double MCDateTime, bool isMC)
{
	string ex(ExchangeName);
	double magicnumber = isMC ? 25569 : 25567;
	long long epoch = floor(long double(MCDateTime - magicnumber) *  86400000);
	using timepoint_type = std::chrono::time_point< std::chrono::system_clock, std::chrono::milliseconds>;
	timepoint_type converted{ std::chrono::milliseconds{epoch} };
	//system_clock::time_point target = time_point_cast<std::chrono::system_clock::duration>(converted);
	//auto tz = make_zoned(rtrim2(ex), target);
	//auto epochOut = floor<milliseconds>(tz.get_local_time());
	//auto rt= epochOut.time_since_epoch().count() / double(86400000) + magicnumber;
	//return rt;
	return floor<milliseconds>(make_zoned(rtrim2(ex), time_point_cast<std::chrono::system_clock::duration>(converted)).get_local_time()).time_since_epoch().count() / double(86400000) + magicnumber;

}


void _stdcall SetLocal2GMTBias() {
	DebugOut() << "SetLocal2GMTBias1";
	auto current_time = system_clock::now();
	DebugOut() << "SetLocal2GMTBias2";
	auto local_time = make_zoned(current_zone(), current_time);
	DebugOut() << "SetLocal2GMTBias3";
	Local2GMTbias = local_time.get_local_time().time_since_epoch() - current_time.time_since_epoch();
	DebugOut() << "SetLocal2GMTBias4";

	//if (DB != nullptr) {
	//	DB->oLocal2GMTbias = local_time.get_local_time().time_since_epoch() - current_time.time_since_epoch();
	//}
}
double _stdcall ConvertLocalDateTimeToTimeZoneUsingLocalBias(LPSTR ExchangeName, double MCDateTime, bool isMC) {
	string ex(ExchangeName);
	double magicnumber = isMC ? 25569 : 25567;
	long long epoch = floor(long double(MCDateTime - magicnumber) * 86400000);
	using timepoint_type = std::chrono::time_point< std::chrono::system_clock, std::chrono::milliseconds>;
	timepoint_type converted{ std::chrono::milliseconds{epoch} };
	//system_clock::time_point target = time_point_cast<std::chrono::system_clock::duration>(converted);
	//auto tz = make_zoned(rtrim2(ex), target);
	//auto epochOut = floor<milliseconds>(tz.get_local_time());
	//auto rt= epochOut.time_since_epoch().count() / double(86400000) + magicnumber;
	//return rt;
	return floor<milliseconds>(make_zoned(rtrim2(ex), time_point_cast<std::chrono::system_clock::duration>(converted) - Local2GMTbias).get_local_time()).time_since_epoch().count() / double(86400000) + magicnumber;

}

