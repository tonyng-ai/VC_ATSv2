#pragma once

#include "date.h"  // must be the first one in the file
#include "tz.h"
using namespace date;

#include "StarODBC.h"

unsigned long long msecSinceEpoch()
{
	using namespace std::chrono;
	auto now = high_resolution_clock::now();
	//				    													  18446742654331250068
	//              														  18446741420092000000
	//																		  1420092000000 45 yrs 	
	auto msec = duration_cast<milliseconds>(now.time_since_epoch()).count() - 18446741420092000000; //- 45 yrs
	return msec;
	//std::chrono::milliseconds(GetTickCount64());
}

static inline string& ltrim(string& s)
{
	s.erase(s.begin(), find_if_not(s.begin(), s.end(), [](int c) {return isspace(c); }));
	return s;
}

static inline string& rtrim(string& s)
{
	s.erase(find_if_not(s.rbegin(), s.rend(), [](int c) {return isspace(c); }).base(), s.end());
	return s;
}

static inline string trim(const string& s)
{
	string t = s;
	return ltrim(rtrim(t));
}

ODBC_Class::ODBC_Class()
{

	
	oRc = SQL_SUCCESS;
	oRc = SQLSetEnvAttr(
		NULL,  // make process level cursor pooling
		SQL_ATTR_CONNECTION_POOLING,
		(SQLPOINTER)SQL_CP_ONE_PER_DRIVER, //(SQLPOINTER)SQL_CP_DRIVER_AWARE, //(SQLPOINTER)SQL_CP_ONE_PER_HENV,  //(SQLPOINTER)SQL_CP_ONE_PER_DRIVER,
		SQL_IS_INTEGER);
	if (oRc == SQL_SUCCESS || oRc == SQL_SUCCESS_WITH_INFO) {
		DebugOut() << "SQLSetEnvAttr SQL_SUCCESS";
		// Allocate An Environment Handle
		//oRc = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &oEnvHnd);
		oRc = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &oEnvHnd);
		if (oRc == SQL_SUCCESS || oRc == SQL_SUCCESS_WITH_INFO) {
			DebugOut() << "SQLAllocHandle SQL_SUCCESS";
			oRc = SQLSetEnvAttr(oEnvHnd, SQL_ATTR_ODBC_VERSION, (SQLPOINTER*)SQL_OV_ODBC3_80, SQL_IS_INTEGER); //(SQLPOINTER)SQL_OV_ODBC3, SQL_IS_UINTEGER);
			if (oRc == SQL_SUCCESS || oRc == SQL_SUCCESS_WITH_INFO) {
				DebugOut() << "SQLSetEnvAttr Succeed";
				oRc = SQLAllocHandle(SQL_HANDLE_DBC, oEnvHnd, &oConnHnd);
				if (oRc == SQL_SUCCESS || oRc == SQL_SUCCESS_WITH_INFO) {
					DebugOut() << "Create oConnHnd Succeed";
				}
				else {
					DebugOut() << "Create oConnHnd Failed";
					oCHECK_HANDLE(SQL_HANDLE_DBC, oConnHnd, oRc, __LINE__, __FUNCTION__);
				}
			}
			else {
				DebugOut() << "SQLSetEnvAttr Failed";
				oCHECK_HANDLE(SQL_HANDLE_ENV, oEnvHnd, oRc, __LINE__, __FUNCTION__);
			}
		}
		else {
			DebugOut() << "SQLAllocHandle  Falied";
			oCHECK_HANDLE(SQL_HANDLE_DBC, oConnHnd, oRc, __LINE__, __FUNCTION__);
		}
	}
	else {
		DebugOut() << "SQLSetEnvAttr Falied ";
		oCHECK_HANDLE(SQL_HANDLE_ENV, oEnvHnd, oRc, __LINE__, __FUNCTION__);
	}

}
ODBC_Class::~ODBC_Class()
{


	//	SQLRETURN oRc = SQL_SUCCESS;
	if (oStmtHnd) {
		SQLFreeHandle(SQL_HANDLE_STMT, oStmtHnd);
		oStmtHnd = NULL;
		DebugOut() << "SQLFreeHandle oStmtHnd";
	}
	// Disconnect From The Northwind Sample Database


	// Free The Connection Handle
	if (oConnHnd) {
		SQLDisconnect(oConnHnd);
		SQLFreeHandle(SQL_HANDLE_DBC, oConnHnd);
		oConnHnd = NULL;
		DebugOut() << "SQLFreeHandle oConnHnd";
	}



	// Free The Environment Handle
	if (oEnvHnd) {
		SQLFreeHandle(SQL_HANDLE_ENV, oEnvHnd);
		oEnvHnd = NULL;
		DebugOut() << "SQLFreeHandle oEnvHnd";

	}


	//			OutputDebugString(sqlstate, message);

}

int ODBC_Class::SetConnection(LPSTR ConnectionStr)
{

	if (oConnHnd != NULL)
	{
		SQLCHAR retconstring[1025];
		//string connection_string("Driver={SQL Server Native Client 10.0};Server=127.0.0.1;Database = Fund2; Uid=sa;Pwd=Fund1178Fund; MARS_Connection = yes;");
		string connection_string(ConnectionStr);
		DebugOut() << connection_string;
		oRc = SQLDriverConnect(oConnHnd,
			NULL,
			(SQLCHAR*)connection_string.c_str(),
			SQL_NTS,
			retconstring,
			1025,
			NULL,
			SQL_DRIVER_NOPROMPT);
		SQLSMALLINT i = 21;
		auto rc = SQLGetConnectAttr(oConnHnd, SQL_COPT_SS_CONNECT_RETRY_COUNT, &i, SQL_IS_INTEGER, NULL);
		rc = SQLGetConnectAttr(oConnHnd, SQL_COPT_SS_CONNECT_RETRY_INTERVAL, &i, SQL_IS_INTEGER, NULL);

		if (oRc == SQL_SUCCESS || oRc == SQL_SUCCESS_WITH_INFO) {
			DebugOut() << "SQLDriverConnect SUCCESS_WITH_INFO";
			oRc = SQLAllocHandle(SQL_HANDLE_STMT, oConnHnd, &(oStmtHnd));
			if (oRc == SQL_SUCCESS || oRc == SQL_SUCCESS_WITH_INFO) {
				DebugOut() << "SQL_HANDLE_STMT Handle created SUCCESS";
				return 1;
			}
			else {
				DebugOut() << "SQL_HANDLE_STMT Handle Not created";
				oCHECK_HANDLE(SQL_HANDLE_DBC, oStmtHnd, oRc, __LINE__, __FUNCTION__);
				return -1;
			}
		}
		else
		{
			DebugOut() << "SQLDriverConnect Failed";
			oCHECK_HANDLE(SQL_HANDLE_DBC, oConnHnd, oRc, __LINE__, __FUNCTION__);
			return -1;
		}
	}
	return -1;
}

void ODBC_Class::GetBrokerAccountIDandATSID()
{
	SQLRETURN rc = SQL_SUCCESS;

	SQLLEN lParam1Ind = 0;
	SQLLEN   cbName = SQL_NTS;
	string name = oBrokerAccountName;
	SQLBindParameter(oStmtHnd, 1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 80,
		0, (SQLPOINTER)name.c_str(), name.length(),
		&cbName);

	SQLINTEGER OutID = NULL;
	rc = SQLBindParameter(oStmtHnd, 2, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &OutID, sizeof(OutID), &lParam1Ind);

	SQLINTEGER OutID2 = NULL;
	rc = SQLBindParameter(oStmtHnd, 3, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &OutID2, sizeof(OutID2), &lParam1Ind);

	SQLINTEGER OutID3 = NULL;
	rc = SQLBindParameter(oStmtHnd, 4, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &OutID3, sizeof(OutID3), &lParam1Ind);


	rc = SQLExecDirect(oStmtHnd, (SQLCHAR*)"{CALL fnd.spSTAR_GetBrokerAccountIDandATSID(?,?,?,?)}", SQL_NTS);
	oCHECK_HANDLE(SQL_HANDLE_STMT, oStmtHnd, rc, __LINE__, __FUNCTION__);
	oATSID = OutID;
	oBrokerAccountID = OutID2;
	if (OutID3 == 0) // if isTT = 0
		BrokerPrVsDataPrRatio = 1;
	else
		BrokerPrVsDataPrRatio = 100;
}

int ODBC_Class::FutGetStragIDandSetupAllGlobalVar( )
{
	oIsCatchUp = false;
	oIsChineseExchg = false;
	oIsAgg = false;
	oIsSameTimeZoneAsLocalMachine = false;
	oMKTEntryWaitingTime = 5;
	UnderlyingType = IsFuture;

	SQLRETURN rc = SQL_SUCCESS;

	SQLLEN lParam1Ind = 0;
	SQLLEN   cbName = SQL_NTS;
	char     TimeZone_text[41]{ NULL };
	char     TimeZoneMSSQL_text[81]{ NULL };
	//	TimeZone_text[0]='\0';
		//oTimeZoneName = "abc";
	rc = SQLBindParameter(oStmtHnd, 1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 80,
		0, (SQLPOINTER)oCurrentStrategy.c_str(), oCurrentStrategy.length(),
		&cbName);

	rc = SQLBindParameter(oStmtHnd, 2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 80,
		0, (SQLPOINTER)oBrokerAccountName.c_str(), oBrokerAccountName.length(),
		&cbName);

	SQLINTEGER OutID = NULL;
	SQLINTEGER OutSymbolID = NULL, OutIsChineseExchg = NULL,  OutMKTEntryWaitingTime = 0, OutBrokerAccountID = 0, MicroFutureFactor=0;
	rc = SQLBindParameter(oStmtHnd, 3, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &OutID, sizeof(OutID), &lParam1Ind);
	rc = SQLBindParameter(oStmtHnd, 4, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &OutSymbolID, sizeof(OutSymbolID), &lParam1Ind);
	rc = SQLBindParameter(oStmtHnd, 5, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &OutBrokerAccountID, sizeof(OutBrokerAccountID), &lParam1Ind);
	rc = SQLBindParameter(oStmtHnd, 6, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &OutIsChineseExchg, sizeof(OutIsChineseExchg), &lParam1Ind);
//	rc = SQLBindParameter(oStmtHnd, 5, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &OutIsAggMode, sizeof(OutIsAggMode), &lParam1Ind);
//	rc = SQLBindParameter(oStmtHnd, 6, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &OutIsCatchUp, sizeof(OutIsCatchUp), &lParam1Ind);
	rc = SQLBindParameter(oStmtHnd, 7, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &OutMKTEntryWaitingTime, sizeof(OutMKTEntryWaitingTime), &lParam1Ind);
	rc = SQLBindParameter(oStmtHnd, 8, SQL_PARAM_OUTPUT, SQL_C_CHAR, SQL_VARCHAR, 40,
		0, (SQLPOINTER)TimeZone_text, sizeof(TimeZone_text),
		&cbName);
	rc = SQLBindParameter(oStmtHnd, 9, SQL_PARAM_OUTPUT, SQL_C_CHAR, SQL_VARCHAR, 80,
		0, (SQLPOINTER)TimeZoneMSSQL_text, sizeof(TimeZoneMSSQL_text),
		&cbName);
	SQLINTEGER OutMonth = NULL;
	SQLINTEGER OutYear = NULL, ATSID = NULL, isLong = NULL;

	rc = SQLBindParameter(oStmtHnd, 10, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &OutMonth, sizeof(OutMonth), &lParam1Ind);
	rc = SQLBindParameter(oStmtHnd, 11, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &OutYear, sizeof(OutYear), &lParam1Ind);
	rc = SQLBindParameter(oStmtHnd, 12, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &ATSID, sizeof(ATSID), &lParam1Ind);
	rc = SQLBindParameter(oStmtHnd, 13, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &isLong, sizeof(isLong), &lParam1Ind);
	rc = SQLBindParameter(oStmtHnd, 14, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &MicroFutureFactor, sizeof(MicroFutureFactor), &lParam1Ind);

	rc = SQLExecDirect(oStmtHnd, (SQLCHAR*)"{CALL fnd.spSTAR_FutGetStragInfo(?,?,?,?,?,?,?,?,?,?,?,?,?,?)}", SQL_NTS);
	oCHECK_HANDLE(SQL_HANDLE_STMT, oStmtHnd, rc, __LINE__, __FUNCTION__);
	if (OutID > 0) {
		if (isLong == 1) {
			oLongStrategyID = OutID;
			oLongFutureMonth = OutMonth;
			oLongFutureYear = OutYear;
			oLongStrategy = oCurrentStrategy;
	
		}
		else {
			oShortStrategyID = OutID;
			oShortFutureMonth = OutMonth;
			oShortFutureYear = OutYear;
			oShortStrategy = oCurrentStrategy;
		}
		oSymbolID = OutSymbolID;
		oBrokerAccountID = OutBrokerAccountID;
		oIsChineseExchg = OutIsChineseExchg == 1;
		oMKTEntryWaitingTime = OutMKTEntryWaitingTime;
		oExchangeTimeZone4Cplus = TimeZone_text;
		oExchangeTimeZone4MSSQL = TimeZoneMSSQL_text;
		oATSID = ATSID;
		oIsLongDirection = isLong;
		oIsSameTimeZoneAsLocalMachine = oMachineTimeZone4CPlus.compare(rtrim(oExchangeTimeZone4Cplus)) == 0;
		oMachineTimeZone4CPlus = current_zone()->name();
		oMicroFutureFactor = MicroFutureFactor;
		//if (OutID3 == 0) // if isTT = 0
	    //  BrokerPrVsDataPrRatio = 1; //no more TT
		//else
		//	BrokerPrVsDataPrRatio = 100;
		return OutID;
	} 
	if (isLong == 1) {
		oLongStrategyID = 0;
		oLongFutureMonth = 0;
		oLongFutureYear = 0;
		oLongStrategy = "";

	}
	else {
		oShortStrategyID = 0;
		oShortFutureMonth = 0;
		oShortFutureYear = 0;
		oShortStrategy = "";
	}
	oSymbolID = 0;
	oBrokerAccountID = 0;
	oIsChineseExchg = FALSE;
	oMKTEntryWaitingTime = 0;
	oMicroFutureFactor = 0;

	return 0;
}

void ODBC_Class::GetSymbolID(LPSTR Symbolin, int& SymbolID)
{
	SQLRETURN rc = SQL_SUCCESS;

	SQLLEN lParam1Ind = 0;
	SQLLEN   cbName = SQL_NTS;
	string Symbol = Symbolin;
	SQLBindParameter(oStmtHnd, 1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 12,
		0, (SQLPOINTER)Symbol.c_str(), Symbol.length(),
		&cbName);
	SQLINTEGER OutSymbolID = NULL;
	rc = SQLBindParameter(oStmtHnd, 2, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &OutSymbolID, sizeof(OutSymbolID), &lParam1Ind);
	rc = SQLExecDirect(oStmtHnd, (SQLCHAR*)"{CALL fnd.spSTAR_GetSymbolID(?,?)}", SQL_NTS);
	oCHECK_HANDLE(SQL_HANDLE_STMT, oStmtHnd, rc, __LINE__, __FUNCTION__);
	SymbolID = OutSymbolID;
	DebugOut() << "CALL fnd.spSTAR_GetSymbolID " << Symbolin << " " << SymbolID;
}

void ODBC_Class::oCHECK_HANDLE(SQLSMALLINT htype, SQLHANDLE hndl, SQLRETURN frc, int line, const char* location)
{
	if (frc == SQL_ERROR) {
		SQLCHAR     buffer[SQL_MAX_MESSAGE_LENGTH + 1];
		SQLCHAR     sqlstate[SQL_SQLSTATE_SIZE + 1];
		SQLINTEGER  sqlcode;
		SQLSMALLINT length, i = 1;
		const char* constbufStr = nullptr;
		const char* constStateStr = nullptr;

		while (SQLGetDiagRec(htype, hndl, i, sqlstate,
			&sqlcode, buffer, SQL_MAX_MESSAGE_LENGTH + 1,
			&length) == SQL_SUCCESS)
		{

			//printf("SQLSTATE: %s\n", sqlstate);
			DebugOut() << sqlstate;
			//printf("Native Error Code: %ld\n", sqlcode);
			DebugOut() << sqlcode;
			//printf("buffer: %s \n", buffer);
			DebugOut() << buffer;
			DebugOut() << "line:" << line << " function:" << location;

			i++;



		}
	}  /* end check_error*/
}

void ODBC_Class::oCHECK_HANDLE_DebugOut(SQLSMALLINT htype, SQLHANDLE hndl, SQLRETURN frc, int line, const char* location)
{
	if (frc == SQL_ERROR) {
		//TSRuntimeErrorItem tsItem;
		SQLCHAR     buffer[SQL_MAX_MESSAGE_LENGTH + 1];
		SQLCHAR     sqlstate[SQL_SQLSTATE_SIZE + 1];
		SQLINTEGER  sqlcode;
		SQLSMALLINT length, i = 1;
		const char* constbufStr = nullptr;
		const char* constStateStr = nullptr;

		while (SQLGetDiagRec(htype, hndl, i, sqlstate,
			&sqlcode, buffer, SQL_MAX_MESSAGE_LENGTH + 1,
			&length) == SQL_SUCCESS)
		{

			//printf("SQLSTATE: %s\n", sqlstate);
			DebugOut() << sqlstate;
			//printf("Native Error Code: %ld\n", sqlcode);
			DebugOut() << sqlcode;
			//printf("buffer: %s \n", buffer);
			DebugOut() << buffer;
			DebugOut() << "line:" << line << " function:" << location;

			i++;
		}
	}  /* end check_error*/
}


void ODBC_Class::StgGetContractInfo(int& Cap, double& Norminal, int& ContractSize, int& MicroFutureFactor)
{
	SQLLEN   cbName = SQL_NTS;
	SQLLEN	lParam1Ind = 0;
	SQLDOUBLE	OutNorminal = 0;
	SQLINTEGER OutCap = 0, OutContractSize = 0;
	oRc = SQL_SUCCESS;

	SQLINTEGER lStragid;
	//SQLINTEGER lmonth;
	//SQLINTEGER lyear;

	if (oIsLongDirection == 1)
	{
		lStragid = oLongStrategyID;
	}
	else
	{
		lStragid = oShortStrategyID;
	};
	SQLINTEGER lBrokerAccountID = oBrokerAccountID;
	//Output variable must be init. with 0 or esle will return with junk data
	oRc = SQLBindParameter(oStmtHnd, 1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &lStragid, sizeof(lStragid), &lParam1Ind);
	oRc = SQLBindParameter(oStmtHnd, 2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &lBrokerAccountID, sizeof(lBrokerAccountID), &lParam1Ind);
	oRc = SQLBindParameter(oStmtHnd, 3, SQL_PARAM_OUTPUT, SQL_C_DOUBLE, SQL_DOUBLE, 0, 0, &OutNorminal, sizeof(OutNorminal), &lParam1Ind);
	oRc = SQLBindParameter(oStmtHnd, 4, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &OutCap, sizeof(OutCap), &lParam1Ind);
	oRc = SQLBindParameter(oStmtHnd, 5, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &OutContractSize, sizeof(OutContractSize), &lParam1Ind);

	if (UnderlyingType == IsFuture)
	{
		oRc = SQLBindParameter(oStmtHnd, 6, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &MicroFutureFactor, sizeof(MicroFutureFactor), &lParam1Ind);
		oRc = SQLExecDirect(oStmtHnd, (SQLCHAR*)"{CALL fnd.spSTAR_FutStgGetContractInfo(?,?,?,?,?,?)}", SQL_NTS);
	}
	else if (UnderlyingType == IsStock)
	{
		oRc = SQLExecDirect(oStmtHnd, (SQLCHAR*)"{CALL fnd.spSTAR_StkStgGetContractInfo(?,?,?,?,?)}", SQL_NTS);
	}
	oCHECK_HANDLE(SQL_HANDLE_STMT, oStmtHnd, oRc, __LINE__, __FUNCTION__);
	if (oRc == SQL_SUCCESS) {
		Norminal = OutNorminal;
		Cap = OutCap;
		ContractSize = OutContractSize;
		oModelCap = OutCap;
		
	}
	else
	{
		Norminal = 0;
		Cap = 0;
		ContractSize = 0;
		oModelCap = 0;

	}
}



void print_error(SQLSMALLINT htype, SQLHANDLE hndl, SQLRETURN frc, int line, char* file)
{
	SQLCHAR     buffer[SQL_MAX_MESSAGE_LENGTH + 1];
	SQLCHAR     sqlstate[SQL_SQLSTATE_SIZE + 1];
	SQLINTEGER  sqlcode;
	SQLSMALLINT length, i;
	//SQLRETURN   prc;
	//printf("return code = %d reported from file: %s, line: %d\n",frc, file, line);
	i = 1;
	while (SQLGetDiagRec(htype, hndl, i, sqlstate,
		&sqlcode, buffer, SQL_MAX_MESSAGE_LENGTH + 1,
		&length) == SQL_SUCCESS)
	{
		//printf("SQLSTATE: %s\n", sqlstate);
		DebugOut() << sqlstate;
		//printf("Native Error Code: %ld\n", sqlcode);
		DebugOut() << sqlcode;
		//printf("buffer: %s \n", buffer);
		DebugOut() << buffer;
		i++;
	}
}  /* end print_error */

   //original will quite MC with exit(0); #define CHECK_HANDLE( htype, hndl, rc ) if ( rc == SQL_ERROR ) {check_error (htype,hndl,rc,__LINE__,__FILE__);exit(0); }
#define CHECK_HANDLE( htype, hndl, rc ) if ( rc == SQL_ERROR ) {check_error (htype,hndl,rc,__LINE__,__FILE__); }
void check_error(SQLSMALLINT htype, SQLHANDLE hndl, SQLRETURN frc, int line, char* file)
{

	//SQLCHAR         cli_sqlstate[SQL_SQLSTATE_SIZE + 1];
	//SQLINTEGER      cli_sqlcode;
	switch (frc)
	{
	case SQL_SUCCESS:
		break;
	case SQL_INVALID_HANDLE:
		//printf("check_error> SQL_INVALID HANDLE \n");
		DebugOut() << "check_error> SQL_INVALID HANDLE";
		break;
	case SQL_ERROR:
		//printf("check_error> SQL_ERROR\n");
		DebugOut() << "check_error> SQL_ERROR";
		break;
	case SQL_SUCCESS_WITH_INFO:
		//printf("check_error>  SQL_SUCCESS_WITH_INFO\n");
		DebugOut() << "check_error>  SQL_SUCCESS_WITH_INFO";
		break;
	case SQL_NO_DATA_FOUND:
		//printf("check_error> SQL_NO_DATA_FOUND\n");
		DebugOut() << "check_error> SQL_NO_DATA_FOUND";
		break;
	default:
		//printf("check_error> Received oRc from api oRc=%i\n", frc);
		DebugOut() << "check_error> Received oRc from api oRc" << frc;
		break;
	} /*end switch*/
	print_error(htype, hndl, frc, line, file);
}  /* end check_error*/


