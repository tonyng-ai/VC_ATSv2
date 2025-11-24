// TestDateCOnsole.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#pragma once

#include "HelperFunctions.h" 
//These must defined 1st or it wont compile
#include "date.h"
#include "tz.h"
using namespace date;
using namespace std::chrono;
using namespace std;



//#ifndef __wtypes_h__
//#include <wtypes.h>
//#endif
//#ifndef __WINDEF_
//#include <windef.h>
//#endif
//#ifndef _WINUSER_
//#include <winuser.h>
//#endif
//#ifndef __RPC_H__
//#include <rpc.h>
//#endif
//


//#include "TestStarDB.h"
#include <stdio.h>
#include <time.h>
#include <cassert>
#include <cmath>
#include <iostream>








#include <string>
#include <regex>





std::string ltrim(const std::string& s) {
    return std::regex_replace(s, std::regex("^\\s+"), std::string(""));
}

std::string rtrim(const std::string& s) {
    return std::regex_replace(s, std::regex("\\s+$"), std::string(""));
}

std::string trim(const std::string& s) {
    return ltrim(rtrim(s));
}

//#include"StarODBC.h"
//
//ODBC_Class* DB = nullptr;
//void setdb(ODBC_Class& db) {
//    DB = &db;
//}
//
//void _stdcall db2_GetSymbolDateTime(int& yr, int& tm, int& tms)
//{
//    //using namespace std::chrono;
//
//    yr = 0; tm = 0;
//    if (DB != nullptr)
//    {
//        if (DB->oIsSameTimeZoneAsLocalMachine == false) {
//            auto target_now = make_zoned(rtrim(DB->oExchangeTimeZone4Cplus), system_clock::now());
//            yr = std::stoi(format("1%y%m%d", target_now));
//            tm = std::stoi(format("%I%M", target_now));
//            tms = std::stoi(format("%I%M%S", target_now));
//        }
//        else {
//            yr = 0;
//            tm = 0;
//            tms = 0;
//        }
//    }
//}
//
//void _stdcall GetTimeZoneDateTime(LPSTR ExchangeName, int& yr, int& tm, int& tms)
//{
//    string ex(ExchangeName);
//    auto target_now = make_zoned(rtrim(ex), system_clock::now());
//    yr = std::stoi(format("1%y%m%d", target_now));
//    tm = std::stoi(format("%I%M", target_now));
//    tms = std::stoi(format("%I%M%S", target_now));
//}
//
//void __stdcall db2_SetStkStrategy_L(LPSTR pLongStrategy, int& LongID, string  BrkAccountName, int IsUsingATS, int IsProductionMode, int& NumContracts, int& ModelCap)
//{
//    //ODBC_Class * DB = (ODBC_Class *)(__int64)pELObjOut->Properties->ItemsByInteger[1];
//    //DebugOut() << "DB=" << DB;
//    if (DB != nullptr)
//    {
//
//        //DB->oLongFutureMonth = contractmth;
//        //DB->oLongFutureYear = contractyr;
//        DB->oLongStrategy = pLongStrategy;
//        DB->oCurrentStrategy = pLongStrategy;
//        //FutGetStragID will set oLongFutureMonth and oLongFutureYear from the DB
//        DB->StkGetStragID(DB->oLongStrategy, DB->oLongStrategyID, DB->oLongSymbolID);
//        DB->oIsLongDirection = 1;
//        DB->UnderlyingType = IsStock;
//        DB->oBrokerAccountName = BrkAccountName;
//        DB->oIsUsingATS = IsUsingATS;
//        //DebugOut() << "Before Brk";
//        DB->GetBrokerAccountIDandATSID();
//        //DebugOut() << "Before StkGetContractInfo";
//        DB->StkGetContractInfo();
//        ModelCap = DB->oModelCap;
//        NumContracts = DB->oContractSize;
//        DB->oIsProductionMode = IsProductionMode;
//        //DB->pEasyLangObj = pELObjOut;
//        //DebugOut() << "Before UPDATE fnd.ActiveATS SET ATSOff";
//        string s;
//        if (IsUsingATS == 0) {
//            s = "UPDATE fnd.ActiveATS SET ATSOff = 1 WHERE ATSID = " + to_string(DB->oATSID);
//        }
//        else
//        {
//            s = "UPDATE fnd.ActiveATS SET ATSOff = 0 WHERE ATSID = " + to_string(DB->oATSID);
//        }
//        DB->oRc = SQLExecDirect(DB->oStmtHnd, (SQLCHAR*)s.c_str(), SQL_NTS);
//        DB->oCHECK_HANDLE(SQL_HANDLE_STMT, DB->oStmtHnd, DB->oRc, __LINE__, __FUNCTION__);
//        //     	DebugOut() << " Strategy LongID:" << DB->oLongStrategyID << " Name:" << DB->oLongStrategy << " ATSID:" << DB->oATSID << " BrokerID:" << DB->oBrokerAccountID << " Contracts:" << DB->oContractSize << " NoonContracts:" << DB->oNoonContractSize << " NoonTime:" << DB->oNoonTime << " NoonContracts2:" << DB->oNoonContractSize2 << " NoonTime2:" << DB->oNoonTime2;
//        DebugOut() << "LongID:" << DB->oLongStrategyID << ":" << DB->oLongStrategy << " ATS:" << DB->oATSID << " Brk:" << DB->oBrokerAccountID << " Size:" << DB->oContractSize << " NoonTime> " << DB->oNoonContractSize << " : " << DB->oNoonTime << "  " << DB->oNoonContractSize2 << " : " << DB->oNoonTime2 << "  " << DB->oNoonContractSize3 << " : " << DB->oNoonTime3;
//
//        LongID = DB->oLongStrategyID;
//    }
//}
//
//int __stdcall db2_SetConnection(LPSTR ConnectionStr)
//{
//
//    //ODBC_Class * DB = (ODBC_Class *)(__int64)pELObjOut->Properties->ItemsByInteger[1];
//    DebugOut() << "db2_SetConnection=" << DB;
//    if (DB != nullptr)
//    {
//
//        //				if (DB->oRc == SQL_SUCCESS || DB->oRc == SQL_SUCCESS_WITH_INFO) {
//        if (DB->oConnHnd != NULL)
//        {
//            SQLCHAR retconstring[1025];
//            //string connection_string("Driver={SQL Server Native Client 10.0};Server=127.0.0.1;Database = Fund2; Uid=sa;Pwd=Fund1178Fund; MARS_Connection = yes;");
//            string connection_string(ConnectionStr);
//            DebugOut() << connection_string;
//            DB->oRc = SQLDriverConnect(DB->oConnHnd,
//                NULL,
//                (SQLCHAR*)connection_string.c_str(),
//                SQL_NTS,
//                retconstring,
//                1025,
//                NULL,
//                SQL_DRIVER_NOPROMPT);
//            SQLSMALLINT i = 21;
//            auto rc = SQLGetConnectAttr(DB->oConnHnd, SQL_COPT_SS_CONNECT_RETRY_COUNT, &i, SQL_IS_INTEGER, NULL);
//            rc = SQLGetConnectAttr(DB->oConnHnd, SQL_COPT_SS_CONNECT_RETRY_INTERVAL, &i, SQL_IS_INTEGER, NULL);
//
//            if (DB->oRc == SQL_SUCCESS || DB->oRc == SQL_SUCCESS_WITH_INFO) {
//                DebugOut() << "SQLDriverConnect SUCCESS_WITH_INFO";
//                DB->oRc = SQLAllocHandle(SQL_HANDLE_STMT, DB->oConnHnd, &(DB->oStmtHnd));
//                if (DB->oRc == SQL_SUCCESS || DB->oRc == SQL_SUCCESS_WITH_INFO) {
//                    DebugOut() << "SQL_HANDLE_STMT Handle created SUCCESS";
//                    return 1;
//                }
//                else {
//                    DebugOut() << "SQL_HANDLE_STMT Handle Not created";
//                    DB->oCHECK_HANDLE(SQL_HANDLE_DBC, DB->oStmtHnd, DB->oRc, __LINE__, __FUNCTION__);
//                    return -1;
//                }
//            }
//            else
//            {
//                DebugOut() << "SQLDriverConnect Failed";
//                DB->oCHECK_HANDLE(SQL_HANDLE_DBC, DB->oConnHnd, DB->oRc, __LINE__, __FUNCTION__);
//                return -1;
//            }
//        }
//        return -1;
//    }
//    //			}
//    return 0;
//}
//
//void _stdcall db2_GetSymbolDateTime(int& date_, int& tm, int& tms, int& totalMin, int& totalSec) {
//    //using namespace std::chrono;
//
//    date_ = 0; tm = 0; tms = 0; totalMin = 0; totalSec = 0;
//    if (DB != nullptr)
//    {
//        if (DB->oIsSameTimeZoneAsLocalMachine == false) {
//            auto target_now = make_zoned(rtrim2(DB->oExchangeTimeZone4Cplus), system_clock::now());
//            date_ = std::stoi(format("1%y%m%d", target_now));
//            tm = std::stoi(format("%I%M", target_now));
//            tms = std::stoi(format("%I%M%S", target_now));
//            auto nowSec = floor<seconds>(target_now.get_local_time());
//            auto dpSec = floor<days>(nowSec);
//            auto timeSec = make_time(nowSec - dpSec);
//            //int hours = timeSec.hours().count();
//            //int minutes = timeSec.minutes().count();
//            //int seconds = timeSec.seconds().count();
//            totalSec = int(timeSec.to_duration().count());
//            totalMin = totalSec / 60;
//
//        }
//    }
//}
//
//double _stdcall db2_ConvertDateTimeToTimeZone(double MCDateTime, bool isMC = true)
//{
//    if (DB != nullptr)
//    {
//        if (DB->oIsSameTimeZoneAsLocalMachine == false) {
//            //double magicnumber = isMC ? 25569 : 25567;
//            //long epoch = floor((MCDateTime - magicnumber) * 86400000);
//            //using timepoint_type = std::chrono::time_point< std::chrono::system_clock, std::chrono::milliseconds>;
//            //timepoint_type converted{ std::chrono::milliseconds{epoch} };
//            //system_clock::time_point target = time_point_cast<std::chrono::system_clock::duration>(converted);
//            //auto tz = make_zoned(rtrim2(DB->oExchangeTimeZone4Cplus), target);
//            //auto epochOut = floor<milliseconds>(tz.get_local_time());
//            //return epochOut.time_since_epoch().count() / double(86400000) + magicnumber;
//
//            double magicnumber = isMC ? 25569 : 25567;
//            long long epoch = floor((MCDateTime - magicnumber) * 86400000);
//            using timepoint_type = std::chrono::time_point< std::chrono::system_clock, std::chrono::milliseconds>;
//            timepoint_type converted{ std::chrono::milliseconds{epoch} };
//            return floor<milliseconds>(make_zoned(rtrim2(DB->oExchangeTimeZone4Cplus), time_point_cast<std::chrono::system_clock::duration>(converted)).get_local_time()).time_since_epoch().count() / double(86400000) + magicnumber;
//
//        }
//        return MCDateTime;
//    }
//    return 0;
//}
//double _stdcall ConvertDateTimeToTimeZone(LPSTR ExchangeName,double MCDateTime, bool isMC = true)
//{
//        string ex(ExchangeName);
//        double magicnumber = isMC ? 25569 : 25567;
//        long long epoch = floor(long double(MCDateTime - magicnumber) * 86400000);
//        using timepoint_type = std::chrono::time_point< std::chrono::system_clock, std::chrono::milliseconds>;
//        timepoint_type converted{ std::chrono::milliseconds{epoch} };
//        //system_clock::time_point target = time_point_cast<std::chrono::system_clock::duration>(converted);
//        //auto tz = make_zoned(rtrim2(ex), target);
//        //auto epochOut = floor<milliseconds>(tz.get_local_time());
//        //auto rt= epochOut.time_since_epoch().count() / double(86400000) + magicnumber;
//        //return rt;
//        return floor<milliseconds>(make_zoned(rtrim2(ex), time_point_cast<std::chrono::system_clock::duration>(converted)).get_local_time()).time_since_epoch().count() / double(86400000) + magicnumber;
//}
//

#include "StarDB.h"


using namespace date;
using namespace std::chrono;


int main()
{
    //auto now = system_clock::now();
    //auto offset = hours{ -4 };
    ////zoned_seconds zt = { "America/New_York", local_days{2017_y / jul / 5} };

    //auto t = make_zoned(current_zone(), system_clock::now());
    //std::cout << format("%a, %b %d %Y at %I:%M:%S %p %Z\n", t) ;
    //std::cout << make_zoned("Asia/Hong_Kong", system_clock::now()) << '\n';
    //std::cout << format("%Z\n", make_zoned(current_zone(), system_clock::now()));
    //std::cout << make_zoned("Asia/Hong_Kong",
    //    sys_days{ 2016_y / sep / 20 } +23h + 45min) << '\n';
    //std::cout << make_zoned("Asia/Hong_Kong",
    //    local_days{ 2016_y / sep / 20 } +16h + 45min) << '\n';

    //auto utc_now = system_clock::now();
    //auto pdt_now = make_zoned(current_zone(), utc_now);
    //std::cout << format("%a, %b %d %Y at %I:%M %p %Z\n", pdt_now);
    ////Thu, Jan 30 2020 at 01:25 AM PST   
    //std::cout << format("%a, %b %d %Y at %I:%M:%S %p %Z\n", floor<seconds>(utc_now));
    ////Thu, Jan 30 2020 at 09:25:20 AM UTC
    //std::cout << format("%F %T\n", floor<seconds>(utc_now));
    ////2020-01-30 09:25:20
    auto adf = current_zone();
    auto zone = locate_zone("Asia/Hong_Kong");
    auto now = floor<milliseconds>(system_clock::now());
    auto localtm = zone->to_local(now);
    cout << now << "  UTC" << endl;
    cout << localtm << endl;
    auto target_now = make_zoned(rtrim("Asia/Hong_Kong           "), system_clock::now());
    std::cout << "HK:  " << std::stoi(format("1%y%m%d", target_now));
    std::cout << " " << std::stoi(format("%I%M", target_now));


    auto nowSec = floor<seconds>(target_now.get_local_time());
    auto nowMin = floor<minutes>(target_now.get_local_time());
    auto dpSec = floor<days>(nowSec);
    auto dpMin = floor<days>(nowMin);
    auto timeSec = make_time(nowSec - dpSec);
    auto timeMin = make_time(nowMin - dpMin);
    int hours = timeSec.hours().count();
    int minutes = timeSec.minutes().count();
    int seconds = int(timeSec.seconds().count());
    int totalSec = int(timeSec.to_duration().count());
    int totalMin = int(timeMin.to_duration().count());

    cout << endl << " HK hr:" << hours << " " << minutes << " " << seconds << " TotalSec:" << totalSec << " " << hours * 3600 + minutes * 60 + seconds << " TotalMin:"
        << totalMin << " " << hours * 60 + minutes << " sec/60 " << totalSec / 60 << endl;
    //1200130 542
    char a[] = { 'C', 'O', 'D', 'E',NULL };

    char b[] = "geeksforgeeks";


    string s_a = a;
    string s_b = b;

    cout << endl << s_a << endl;
    cout << s_b << endl;

    string StragTZ  = "America/Los_Angeles          ";
    string StragTZ2 = "America/Los_Angeles";
    auto localTZ(current_zone()->name());
    //string localTZ("Asia/Hong_Kong");


    cout << localTZ << " " << localTZ.compare(rtrim(StragTZ)) << " " << localTZ.compare(rtrim(StragTZ2)) << " " << localTZ.compare("_") << endl;

    ODBC_Class db;
    setdb(db);
    string con("Driver={ODBC Driver 17 for SQL Server};Server=gfprod;Database = Fund2; Uid=dbtrader;Pwd=dbtrader; MARS_Connection = yes;");
    LPSTR s = const_cast<char*>(con.c_str());
    db2_SetConnection(s);
    //db.StkGetStragID()
    string stg("LH_ES_S_DT_BrkOut                                                                                   ");
    //stk string stg("EF_QQQ_LPRot                                                                                        ");
    LPSTR st = const_cast<char*>(stg.c_str());
    int in1, in2, in3,microfac=0;
    string brk("FutShort");
    db2_FutGetStragIDandSetupAllGlobalVar(st, brk, in1,microfac);
   //stk db2_SetStkStrategy_L(st, in1, brk, 0, 0, in2, in3);
   //db2_SetFutStrategy2_L()
    cout << in1 << " strag timezone:" << db.oExchangeTimeZone4Cplus << " MS:" << db.oExchangeTimeZone4MSSQL << endl;
    if (localTZ.compare(rtrim(db.oExchangeTimeZone4Cplus)) != 0) {
        cout << localTZ << " BAD " << db.oExchangeTimeZone4Cplus;

    }
    else
        cout << localTZ << " OK " << db.oExchangeTimeZone4Cplus;
    int yr, tm, tms, totalmin, totalsec;

    auto test = system_clock::now().time_since_epoch().count();
    //    for (int x1=0; x1 < 100; x1++) {

    db2_GetSymbolDateTime(yr, tm, tms, totalmin, totalsec);
    cout << endl << yr << " " << tm << " " << tms << rtrim2(" dd ") << endl;

    //for stock cout << endl << " Lot Size:" << db2_GetStockLotSize() << endl;
    cout << endl << " is STPLock True:" << db2_IsSTPLockTrue() << endl;
	cout << endl << " is ExitLock True:" << db2_IsExitLockTrue() << endl;

	string stgt("Asia/Hong_Kong");
    //string stg("ETF_REMX_S5DT   ");
    LPSTR stt = const_cast<char*>(stgt.c_str());
    GetTimeZoneDateTime(stt,yr, tm, tms, totalmin, totalsec);
    cout << endl<< " current time Asia/Hong_Kong "  << yr << " " << tm << " " << tms << rtrim2(" dd ") << endl;

    tzdb_list* tz_db2 = new tzdb_list;
   


    SYSTEMTIME stm{}, lt{}, st2, lt2;
    ::GetSystemTime(&stm);
    ::GetLocalTime(&lt);


    cout << "The system time is: " << stm.wHour << ":" << stm.wMinute << ":" << stm.wSecond << endl;
    cout << "The local time is: " << lt.wHour << ":" << lt.wMinute << ":" << lt.wSecond << endl;


    FILETIME sft, lft;
    ::SystemTimeToFileTime(&stm, &sft);
    ::SystemTimeToFileTime(&lt, &lft);

    cout << "The system time in millis is: " << FileTimeToMillis(sft) << endl;
    cout << "The local time in millis is: " << FileTimeToMillis(lft) << endl;

    MillisToSystemTime(FileTimeToMillis(sft), &st2);
    MillisToSystemTime(FileTimeToMillis(lft), &lt2);

    cout << "The system time (post conversion) is: " << st2.wHour << ":" << st2.wMinute << ":" << st2.wSecond << endl;
    cout << "The local time (post conversion) is: " << lt2.wHour << ":" << lt2.wMinute << ":" << lt2.wSecond << endl;


    // create tm with 1/1/2000:
    std::tm timeinfo = std::tm();
    timeinfo.tm_year = 100;   // year: 2000
    timeinfo.tm_mon = 0;      // month: january
    timeinfo.tm_mday = 1;     // day: 1st
    std::time_t tt = std::mktime(&timeinfo);

    system_clock::time_point tp = system_clock::from_time_t(tt);
    system_clock::duration d = system_clock::now() - tp;

    // convert to number of days:
    typedef duration<int, std::ratio<60 * 60 * 24>> days_type;
    days_type ndays = duration_cast<days_type> (d);

    // display result:
    std::cout << ndays.count() << " days have passed since 1/1/2000";
    std::cout << std::endl;
    //    }

    auto now1 = system_clock::now();
    // Convert time_point to signed integral type
    auto integral_duration = now1.time_since_epoch();
    // Convert signed integral type to time_point
    system_clock::time_point dt{ system_clock::duration{integral_duration} };
    // test
    if (dt != now1)
        std::cout << "Failure." << std::endl;
    else
        std::cout << "Success." << std::endl;

    using timepoint_type = std::chrono::time_point<
        std::chrono::system_clock, std::chrono::milliseconds>;

    timepoint_type converted{ std::chrono::milliseconds{1580791198610} };
    system_clock::time_point recovered = time_point_cast<std::chrono::system_clock::duration>(converted);
    cout << format("%a, %b %d %Y at %I:%M:%S %p %Z\n", recovered) << endl;
    string timezonename("Asia/Hong_Kong");
    LPSTR s2 = const_cast<char*>(timezonename.c_str());
    std::cout << std::fixed;
    std::cout << std::setprecision(12);
    cout << ConvertUTCDateTimeToTimeZone(s2, 43863.3070645062, false) << endl;

    auto current_time = system_clock::now();
    auto local_time = make_zoned(current_zone(), current_time);
    //auto Target_time = make_zoned("Asia/Hong_Kong", current_time);
    //auto local_time = make_zoned("America/New_York", current_time);
 
    auto Local2GMTbias = local_time.get_local_time().time_since_epoch() - current_time.time_since_epoch();
    //auto GMT2Targetbias = Target_time.get_local_time().time_since_epoch() - current_time.time_since_epoch();

    cout << format("Local: %T\n", local_time) << format("%T\n", current_time) << format("%T\n", Local2GMTbias) << "  " << format("%I\n", Local2GMTbias) << " " << format("%M\n", Local2GMTbias) << endl;

    //cout << format("Target: %T\n", Target_time) << format("%T\n", GMT2Targetbias) << "  " << format("%I\n", GMT2Targetbias) << " " << format("%M\n", GMT2Targetbias) << endl;

    //auto local_time2 = make_zoned("America/New_York", current_time -  bias);
    auto local_time2 = make_zoned(current_zone(), current_time - Local2GMTbias);
    cout << format("%T\n", local_time2);

//    string st3("Asia/Hong_Kong");
    string st3("America/Chicago");
    SetLocal2GMTBias();
    cout << ConvertLocalDateTimeToTimeZoneUsingLocalBias(const_cast<char*>(st3.c_str()), 43863.717801929,false) << endl ; //Passed Test >> 43864.384468587959 for hk
    
    //New Futures testing
//    string stg("TestGen53L                                                                                          ");
    //string stg("ETF_REMX_S5DT   ");
    //LPSTR st = const_cast<char*>(stg.c_str());
    string ordnm("Entry exit");
    string stpnm("STP new");
    double range(2.2), EntryPrice(0.0),EntryDateTime(0.0),STPPrice(0.0),Nominal(0.0),SymbolPr(200.23);
    int Cap(0),contractsize(4),_Date(0),_Time(0),AskQUan(0),pos(0),mfactor(0);
    LPSTR lpordnm = const_cast<char*>(ordnm.c_str());
    LPSTR lpstpnm = const_cast<char*>(stpnm.c_str());
   // db2_StgGetCap(contractsize); 
    //db2_StgGetNorminal(EntryPrice);
    db2_StgGetContractInfo(Cap, Nominal, contractsize,mfactor);
    cout << " Contract:" << contractsize << " Norminal:" << Nominal << " Cap:" << Cap << " microfactor:" << mfactor << endl;
    int rt = db2_IsMKTExitPending();
    if (rt == 1){
        cout << "MKT order is pending" << endl;
    }
    else if (rt==0)
    {
        cout << "MKT order is not pending" << endl;
    }
    else
    {
        cout << "MKT order has error!!" << endl;

    }

    //First Round
    //db2_SetSymbolPrice(200.23);
    //db2_BuyMKTEntry_L(lpordnm, contractsize, lpstpnm, range);
    //db2_MKTEntry(lpordnm, lpstpnm, range, contractsize);


    //Second Round
    //db2_GetEntryPriceDateTime(EntryPrice, _Date, _Time, EntryDateTime);
    //cout << EntryPrice << " " << _Date << " " << _Time << " " << EntryDateTime << endl;
    //db2_GetAskQuan(AskQUan);
    //cout << AskQUan << endl;
    //db2_UpdateSTP_L(lpstpnm, 150.15);
    //db2_GetSTPPrice(STPPrice);
    //cout << STPPrice << endl;
    //db2_GetPosPrice_L(pos, currentPrice);
    //cout << pos << " " << currentPrice << endl;
    //db2_Cancel_L();
    //db2_SellLMTExit_L(lpordnm, 2, 100, 600);

}
// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
