#ifndef STARODBC_H
#define STARODBC_H

#pragma once

#define IsSimulation 0
#define IsProduction 1
#define UNDEFINED_ERROR 10
#define GET_BOOLEAN_ELEM_LOC_OUT_OF_RANGE 20
#define GET_NAMED_BOOL_NO_GV_NAME 30
#define GET_NAMED_BOOL_ILLEGAL_GV_NAME 40
#define GET_NAMED_BOOL_BYNUM_ERR 50
#define _SQL_ERROR 60
#define _SQL_INVALID_HANDLE 61
#define NOT_SQL_SUCCESS 62
#define NO_ODBC_ERR 63
#define Properties_is_zero 64
#define SQL_CONNECTION_ERR 65
#define Set_ODBC_ERROR 66
#define LMT_ 1
#define MKT_ 2
#define STP_ 3
#define LongDirection 1
#define ShortDirection 0 
#define Buy 0
#define Sell 1
#define CloseBuy 2
#define CloseSell 3
#define IsFuture 1
#define IsStock 2
#define IsFX 3
// oOrderEntryType
#define BuyMKTEntry_L 11
#define BuyLMTEntry_L 12
#define SellMKTExit_L 13
#define SellLMTExit_L 14

#define SellMKTEntry_S 21
#define SellLMTEntry_S 22
#define BuyMKTExit_S 23
#define BuyLMTExit_S 24

#define CloseAllMKT_L 31
#define CloseAllLMT_L 32
#define CloseAllMKT_S 33 
#define CloseAllLMT_S 34
// oOrderExitType
#define ExitPos_L      1     
#define ExitAllPos_L   2  
#define ExitPos_S      11  
#define ExitAllPos_S   12
// Order  
#define EntryError -1
#define ExitError -2
#define ManualEntryRoundTripBegins 1
#define LMTEntry 10
#define LMTPending 11
#define LMTPartialFilled 12
#define LMTFullyFilled 13
#define LMTOverFilled 14 //always odd number
#define LMTCanceled 15
#define MKTEntry 20
#define MKTPending 21
#define MKTPartialFilled 22
#define MKTFullyFilled 23 //always odd number
#define MKTOverFilled 24 //always odd number
#define MKTCanceled 25
#define LMTExitAuto 30
#define LMTExitAutoPending 31
#define LMTExitPartial 32
#define MKTExit 40
#define MKTExitPartial 31
#define RoundTripEnd 60
#define CloseAllPosition 70


#include "DebugOut.h"
//#include <Windows.h>
#include "Macros.h"

#include <sql.h>
#include <sqltypes.h>
#include <sqlext.h>
#include <msodbcsql.h>
//#include "HelperFunctions.h"

/* for Nanomsg
#include <pubsub.h>
#include "err.c"
*/
#include <string>
#include <stdio.h>
#include <algorithm>
#include < iomanip > 

#include <system_error>
#include <iostream>
#include <string>
#include <array>

using namespace std;


class ODBC_Class
{

	// Attributes
public:
	//std::common_type_t<std::chrono::duration<long long, std::ratio_multiply<std::hecto, std::nano>>, std::chrono::duration<long long, std::ratio_multiply<std::hecto, std::nano>>> oLocal2GMTbias{};

	/*
	struct Pos
	{
	int id;
	int position;
	double price;
	};
	vector<Pos>oPositions;
	*/
	SQLHANDLE oEnvHnd;
	SQLHANDLE oConnHnd;
	SQLHANDLE oStmtHnd;
	SQLRETURN oRc;

//	bool oIsTestMode{false};
	//Broker Account Info
	int oBrokerAccountID;
	string oBrokerAccountName;
	double oBrokerAccountPNL;
	int oATSID;

	//Strategy info
	int   oExpiredSec;
	int    oStatus;
	int		oLongStrategyID;
	int		oShortStrategyID;
	int		oLongSymbolID;
	int			oShortSymbolID;
	string	oLongStrategy;
	string  oShortStrategy;
	string oCurrentStrategy;
	SQLCHAR	oDirection[2];
	int oIsLongDirection;
	int		oBuyselltype;
	int		oOrdertype;
	int		oBuySellType;
	int     oIsUsingATS = 0;
	bool    oIsChineseExchg = false;
	bool    oIsCatchUp = false;
	bool    oIsAgg = false;
	int oMKTEntryWaitingTime = 0;
	//int oIsProductionMode = IsSimulation;
	int BrokerPrVsDataPrRatio = 1; //IB is 1 and Default value for using Between TT and IQFeed is 100. i.e. TT=200045 IQFeed=2000.45 So its 100 times more


	string  oOrderName;
	string  oExitOrderName;
	//string  oExitAllOrderName;
	string  oSTPName;
	double	oExitAskPrice;
	double	oExitBidPrice;
	//double	oExitAllAskPrice;
	//double	oExitAllBidPrice;
	int 	oExitNumOfContract;
	int 	oExitAskContractSize;
	int     oPositionAskingSize;
	int     oAutoSTPFlag;
	int		oSymbolID;
	//		int     oBrokerID;
	//		int     oATSID;
	//		int     oStatus;
	double	oEntryAskPrice;
	//double  oEntryBidPrice;
	int		oLongFutureMonth;
	int		oLongFutureYear;
	int		oShortFutureMonth;
	int		oShortFutureYear;
	int		UnderlyingType;



	//    @OrderType = '', -- varchar(10) 'LMT','MKT','STP'
	//    @IsParent = 0, -- int
	//    @BuySellType = 0, -- int    buy=0 sell=1 closebuy=2 closesell=3

	int		oPositions;
	double	oPositionPrice;
	double	oSTPPrice;
	double oSymbolPrice;
	int oEntryAskContractSize;
	int oIsNoonTrading;




	int		oPrevBuyselltype;
	int		oPrevOrdertype;

	int		oPrevPositions;

	double	oPrevPositionPrice;
	double	oPrevEntryAskPrice;
	double	oPrevSTPPrice;
	double	oPrevExitPrice;


	ULONGLONG oOrderEntryTime;
	ULONGLONG oSTPTime;
	ULONGLONG oExitTime;
	int TickCounter;
	int oOrderEntryCounter;
	int oOrderExitCounter;
	bool oEntryFlag;
	int oLastOrderEntryCounter;
	// 
	int oOrderEntryType;
	int oOrderExitType;

	double oFXExitPrice;
	string  oFXExitName;
	string oExchangeTimeZone4Cplus;
	string oMachineTimeZone4CPlus;
	string oExchangeTimeZone4MSSQL;
	
	bool isTestMode = false;
	int oNoonTime;
	int oNoonContractSize;
	int oContractSize;
	int oNoonTime2;
	int oNoonContractSize2;
	int oNoonTime3;
	int oNoonContractSize3;
	int oModelCap;
	bool oIsSameTimeZoneAsLocalMachine = false;
	double oPrevExitAskPrice;
	ULONGLONG	oOrderExitTime;
	bool oExitFlag;
	int oMicroFutureFactor;
	int FutGetStragIDandSetupAllGlobalVar();
	//IEasyLanguageObject* pEasyLangObj;
	//
	//SQLHENV henv;
	ODBC_Class(); // Constructor
	~ODBC_Class(); // Destructor
	
	int SetConnection(LPSTR ConnectionStr);

	void GetBrokerAccountIDandATSID();
	
	void GetSymbolID(LPSTR Symbolin, int& SymbolID);
	
	void oCHECK_HANDLE(SQLSMALLINT htype, SQLHANDLE hndl, SQLRETURN frc, int line, const char* location);

	void oCHECK_HANDLE_DebugOut(SQLSMALLINT htype, SQLHANDLE hndl, SQLRETURN frc, int line, const char* location);

	void StgGetContractInfo(int& Cap, double& Norminal, int& ContractSize, int& MicroFutureFactor);

	
};

#endif // STARODBC_H
