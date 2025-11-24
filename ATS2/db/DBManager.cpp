/*
 * DBManager.cpp
 *
 *  Created on: Apr 21, 2020
 *      Author: JX
 */
#define _CRT_SECURE_NO_WARNINGS
#include <so_5_extra/mboxes/round_robin.hpp>
#include <so_5/all.hpp>

#include "DBManager.h"

#ifdef _WIN32
#include <Windows.h>
#endif

#include <string>
#include <cstdint>
#include "../Const.h"
#include "ErrorInfo.h"
#include "WarningInfo.h"

#include "../Logger.h"
#include "ats1/ATSTOMapping.h"
#include "../ATSL2.h"

//Place to call atsly1 as external object
extern ATS::Logger* _log_;
extern ATS::ATSTOMapping  _ats1_mapping_;
extern ATS::ATSL2  _atsL2_;

#define LocalHost "127.0.0.1"

std::int64_t getTime_ms();

namespace ATS {
	so_5::wrapped_env_t sobj1, sobj2, sobj3, sobj4;
	struct ODBCarg1 { std::string greeting; std::string who; };
	const auto rrmbox1 = so_5::extra::mboxes::round_robin::make_mbox(sobj1.environment());
	const auto rrmbox2 = so_5::extra::mboxes::round_robin::make_mbox(sobj2.environment());
	const auto rrmbox3 = so_5::extra::mboxes::round_robin::make_mbox(sobj3.environment());
	const auto rrmbox4 = so_5::extra::mboxes::round_robin::make_mbox(sobj4.environment());


	// A simple worker for handling messages from round-robin mbox.
	class worker_t final : public so_5::agent_t
	{
	public:
		worker_t(
			// Environment to work in.
			context_t ctx,
			// Name of worker.
			std::string name,
			// Round-robin mbox.
			const so_5::mbox_t& src)
			: so_5::agent_t(std::move(ctx))
			, m_name(std::move(name))
		{
			// Subscribe worker to messages from round-robin mbox.
			so_subscribe(src).event(&worker_t::on_task);
		}

	private:
		const std::string m_name;

		//void on_task(mhood_t<std::string> cmd)
		void on_task(mhood_t<ODBCarg1> cmd)
		{
			//sept 10 
			//talk to layer1: 
			//_atsL2_._dm.newOrder();
			//_atsL2_._dm.cancelOrder;
			//_atsL2_._dm.modifyOrder
			//std::cout << m_name << ": " << *cmd << std::endl;
			//DebugOut() << m_name << ": " << cmd->greeting << " " << cmd->who ;

			//_atsL2_._dm.qurey
			_log_->info(m_name + cmd->greeting + cmd->who);
			so_deregister_agent_coop_normally();
		}
	};


DBManager::DBManager() {
	for (int i = 0; i < 5; ++i) {
		sobj1.environment().introduce_coop([&](so_5::coop_t& coop) {
			coop.make_agent< worker_t >(
				"R1worker-" + std::to_string(i + 1),
				std::cref(rrmbox1));
			});
		sobj2.environment().introduce_coop([&](so_5::coop_t& coop) {
			coop.make_agent< worker_t >(
				"R2worker-" + std::to_string(i + 1),
				std::cref(rrmbox2));
			});
		sobj3.environment().introduce_coop([&](so_5::coop_t& coop) {
			coop.make_agent< worker_t >(
				"R3worker-" + std::to_string(i + 1),
				std::cref(rrmbox3));
			});
		sobj4.environment().introduce_coop([&](so_5::coop_t& coop) {
			coop.make_agent< worker_t >(
				"R4worker-" + std::to_string(i + 1),
				std::cref(rrmbox4));
			});

	}

	string con("Driver={ODBC Driver 17 for SQL Server};Server=gfprod;Database = Fund2; Uid=dbtrader;Pwd=dbtrader; MARS_Connection = yes;");
	LPSTR s = const_cast<char*>(con.c_str());


	DB.SetConnection(s);
}

void
DBManager::initDB(std::int32_t atsL2ID)
{
	// the thread (caller) is for DB only, you can use this thread to do multi-thread task
	// no return required
	// can pass more parameters if required such as DB username/password

	so_5::send< ODBCarg1 >(rrmbox1, ODBCarg1{ "Alpha","1" });
	so_5::send< ODBCarg1 >(rrmbox2, ODBCarg1{ "Alpha","2" });
	so_5::send< ODBCarg1 >(rrmbox3, ODBCarg1{ "Alpha","3" });
	so_5::send< ODBCarg1 >(rrmbox4, ODBCarg1{ "Alpha","4" });
	so_5::send< ODBCarg1 >(rrmbox1, ODBCarg1{ "Alpha","5" });
	so_5::send< ODBCarg1 >(rrmbox2, ODBCarg1{ "Alpha","6" });


	_log_->info("init DB ....");
	Sleep(5500);
	///**/
	//OrderInfo oif{}; //setup the
	//oif.setTU(1, 10, 100, 0, 0, 0);
	//oif.set(rand() % 10000, STK, 13.5, 220.4, 0, "USD", BUY, MKT, "Any", 0, 0, 0.01, getTime_ms(), 600, 0,	// required for new order
	//	0, 0, 0);	// always zeros
	//oif.setExt("testAcc");

	std::unordered_map<std::string, std::string> _customize;
	// place first order
	_atsL2_._dm.newOrder(10, 1, 100,
		0, 0, 0,
		rand() % 10000, STK, 13,
		220.4, 0, "USD", BUY,
		MKT, "Any",0,
		0, 0, 0.01,
		getTime_ms(), 600, "testAcc", _customize);

	// place second order
	L1Order templateOrder;
	templateOrder.symbolID = 10;
	templateOrder.strategyID = 1;
	templateOrder.accountID = 100;
	templateOrder.direction = 0;
	templateOrder.futureYear = 0;
	templateOrder.futureMonth =0;
	templateOrder.orderID = rand()%10000;
	templateOrder.underlyingType = STK;
	templateOrder.quantity = 15;
	templateOrder.price = 222;
	templateOrder.auxprice = 0;
	templateOrder.currency = "USD";
	templateOrder.buysell = BUY;
	templateOrder.orderType = MKT;
	templateOrder.exchangeName = "Any";
	templateOrder.futureDay = 0;
	templateOrder.pcFlag = 0;
	templateOrder.parentChildKey = 0;
	templateOrder.range = 0.05;
	templateOrder.baseTime = getTime_ms();
	templateOrder.expireTime = 600;
	templateOrder.fixacc = "testAcc";
	templateOrder.customize = _customize;
	_atsL2_._dm.newOrder(templateOrder);

	// place third order
	L1Order ord(templateOrder);
	ord.orderID = rand() % 10000;
	ord.orderType = LMT;
	ord.price = 232;
	ord.buysell = SELL;
	_atsL2_._dm.newOrder(ord);
}

SysInfo
DBManager::querySysInfo(std::int32_t atsID)//1st function will be called by ATS during init stage
{
	SysInfo sys{};
	//	std::string		_triggerIP;
	//  std::int32_t	_triggerPort;
	
	// this is for ATS1 trigger server
	// set  _triggerPort to zero for ATS2 mode only

	//1 read ATS id
	//2 call store proc for the localhost and port number
	sys.set(std::string(LocalHost),7000); //Setup the trigger server for ATSv1 backward compatibility

	return sys;
}
FixServerInfo
DBManager::queryFixServerInfo(std::int32_t atsID)//2nd function will be called by ATS during init stage
{
	FixServerInfo fixserverinfo{};
	/*
	std::int32_t 	_sessionID;
	std::string 	_sessionName;
	std::string 	_providerclass;

	std::string		_serverIP;
	std::int32_t	_serverPort;

	std::string 	_BeginSstring;
	std::string 	_SenderCompID;
	std::string 	_TargetCompID;
	std::string 	_LoginName;
	std::string 	_LoginPWD;

	bool 			_UseGMTStartEnd;
	std::string 	_StartDay;
	std::string 	_EndDay;
	std::string 	_StartTime;
	std::string 	_EndTime;

	bool 			_UseMS = true;
	bool 			_AlwaysReset = false;
	std::int32_t 	_HeartBeat;
	*/
	//session info from session tables 
	fixserverinfo.set(1010,"TestSession","com.xcompany.fixprovider.IB",
			LocalHost,4004,"FIX.4.2","gfgroup","IB","","",
			"","","07:00:00","05:58:00",30);
	fixserverinfo.setOpt(false,true,true);

	return fixserverinfo;
}
std::vector<TradeUnitInfo>
DBManager::queryTradeUnit(std::int32_t atsID)//3rd function will be called by ATS during init stage
{
	//Only care about on-hand positions
	std::vector<TradeUnitInfo> tulist{};
	/*
		std::int64_t	_StrategyID;
	std::int64_t  	_SymbolID;
	std::int32_t	_AccountID;

	std::int32_t 	_Year;
	std::int32_t 	_Month;
	std::int32_t 	_Day;
	std::int32_t	_Direction;

	std::string 	_Account_name;	// for display propose
	std::string 	_fix_acc;		// fix tag 1

	double			_sym_pos;
	double			_cur_pos;

	double			_max_sym_pos;
	double			_max_cur_pos;

	double			_minitick;
	bool			_regular;
	double			_zero;
	std::int32_t	_underlying_type;

	std::string		_symbol;
	double			_quantity_rate;
*/


	//
	TradeUnitInfo tuinfo{};     

	//                          Brkname  BrkCode
  	tuinfo.set(1,10,100,0,0,0,"testAcc","test",1000,-1000,0,0,0.01,STK,"GOOG");
	tuinfo.setOpt(true,0,1,0);
	tulist.push_back(tuinfo);

	return tulist;
}

// ATSV2 order status, order type, buysell type code is different to ATSV1 
// use _ats1_mapping_.map_order_status[<ATSV1_Order_status>] map to ATSV2 order status
// use _ats1_mapping_.map_order_type[<ATSV1_Order_type>] map to ATSV2 order type
// use _ats1_mapping_.map_buysell_type[<ATSV1_buysell_type>] map to ATSV2 buysell type


std::vector<OrderInfo>
DBManager::queryPendingOrder(std::int32_t atsID)//4th function will be called by ATS during init stage
{
	//STP positions
	//LMT positions
	//Unfilled MKT order
	std::vector<OrderInfo> pendingorders{};
	/*
		std::int64_t	_StrategyID;
	std::int64_t  	_SymbolID;
	std::int32_t	_AccountID;

	std::int32_t 	_Year;
	std::int32_t 	_Month;
	std::int32_t	_Direction;

	// Order info
	double				_quantity;
	double				_price;
	double				_auxprice;

	std::string			_currency;
	std::int32_t		_buysell;
	std::int32_t		_orderType;
	std::string			_exchangeName;

	std::int32_t		_futureDay;

	// Order control
	std::int32_t		_pcFlag;
	std::int64_t		_parentChildKey;
	double				_range;
	std::int64_t		_baseTime;
	std::int32_t		_expireTime;

	double 				_avgprice;
	double				_cumquantity;

	std::int32_t		_status;

	std::string			_account;	// tag 1, 440

	*/
	




	return pendingorders;
}

std::vector<OrderInfo>
DBManager::queryNewOrder(std::int32_t atsID, std::int32_t underlying_type) //Triggered by the ATSv1 triggered server
{
	std::vector<OrderInfo> pendingorders{};
	/*
	std::int64_t	_StrategyID;
	std::int64_t  	_SymbolID;
	std::int32_t	_AccountID;

	std::int32_t 	_Year;
	std::int32_t 	_Month;
	std::int32_t	_Direction;

	// Order info
	double				_quantity;
	double				_price;
	double				_auxprice;

	std::string			_currency;
	std::int32_t		_buysell;
	std::int32_t		_orderType;
	std::string			_exchangeName;

	std::int32_t		_futureDay;			// set to zero

	// Order control
	std::int32_t		_pcFlag;
	std::int64_t		_parentChildKey;
	double				_range;
	std::int64_t		_baseTime;
	std::int32_t		_expireTime;

	double 				_avgprice;		// set to zero
	double				_cumquantity;	// set to zero

	std::int32_t		_status;		// set to zero		

	std::string			_account;	// tag 1, 440

	*/


	OrderInfo oif{};
	oif.setTU(1,10,100,0,0,0);
	oif.set(rand()%10000,STK,13.5,220.4,0,"USD",BUY,MKT,"Any",0,0,0.01,getTime_ms(),600,0,	// required for new order
			0,0,0);	// always zeros
	oif.setExt("testAcc");
	pendingorders.push_back(oif);

	return pendingorders;
}
std::vector<OrderInfo>
DBManager::queryChangeOrder(std::int32_t atsID, std::int32_t underlying_type, std::int64_t orderid)//Triggered by the ATSv1 triggered server
{
	std::vector<OrderInfo> pendingorders{};
	/*
	std::int64_t	_StrategyID;
	std::int64_t  	_SymbolID;
	std::int32_t	_AccountID;

	std::int32_t 	_Year;
	std::int32_t 	_Month;
	std::int32_t	_Direction;

	// Order info
	double				_quantity;
	double				_price;
	double				_auxprice;

	std::int32_t		_expireTime;

	*/


	OrderInfo oif{};
	oif.setTU(1, 10, 100, 0, 0, 0);
	oif.set(rand() % 10000, STK, 13.5, 220.4, 0, "USD", BUY, MKT, "Any", 0, 0, 0.01, getTime_ms(), 600, 0,	0, 0, 0);	
	oif.setExt("testAcc");
	pendingorders.push_back(oif);

	return pendingorders;
}

std::vector<OrderInfo>
DBManager::queryCancelOrder(std::int32_t atsID, std::int32_t underlying_type, std::int64_t orderid)//Triggered by the ATSv1 triggered server
{
	std::vector<OrderInfo> pendingorders{};
	/*
	std::int64_t	_StrategyID;
	std::int64_t  	_SymbolID;
	std::int32_t	_AccountID;

	std::int32_t 	_Year;
	std::int32_t 	_Month;
	std::int32_t	_Direction;

	*/


	OrderInfo oif{};
	oif.setTU(1, 10, 100, 0, 0, 0);
	oif.set(rand() % 10000, STK, 13.5, 220.4, 0, "USD", BUY, MKT, "Any", 0, 0, 0.01, getTime_ms(), 600, 0,	0, 0, 0);	
	oif.setExt("testAcc");
	pendingorders.push_back(oif);

	return pendingorders;
}

//DB Events start here onward. ATSV2 order status, order type, buysell type code is different to ATSV1 
// use _ats1_mapping_.map_2_1[<ATSV2_code>] map to code
void
DBManager::updateOrderStatus(L1Order& l1Order, std::int32_t status, std::string message)	// 2024-02-15
//JX pls add brkid and stgid 
{   
	/*
	1
	
	*/
	//ando: to do implement zeromq and send it to db
	char buf[1024];
	sprintf(buf, "order %ld status changed to %d    ATS1 status %d\n", l1Order.orderID, status, _ats1_mapping_.map_2_1[status]);
	_log_->info(buf);
}

void
DBManager::updateLastSTP(std::int64_t symbolID, std::int64_t strategyID, std::int32_t accountID,
		std::int32_t underlying_type, std::int64_t stp_order_id,
		std::int64_t strategyid ,std::int64_t symbolid,std::int32_t accountid,
		std::int32_t direction,std::int32_t year,std::int32_t month, std::int64_t laststp)
{
	char buf[1024];
	sprintf(buf,"lastSTP changed to %ld for strategyid %ld symbolid %ld accountid %d\n",laststp,strategyid,symbolid,accountid);
	_log_->info(buf);

}

//order changed event:
void
DBManager::updateOrder(L1Order& l1Order, double avgprice, double cumquantity)
{
	char buf[1024];
	sprintf(buf, "order %ld-%d changed quantity %f price %f auxprice %f averageprice %f cumquantity %f \n",
		l1Order.orderID, l1Order.underlyingType, l1Order.quantity, l1Order.price, l1Order.auxprice, avgprice, cumquantity);
	_log_->info(buf);
}

void
DBManager::updateOrderExec(L1Order& l1Order,
	double fillquantity, double fillprice, std::string serverorderid, std::string execid,
	double sym_pos, double cur_pos,
	double orderquantity, double avgprice, double cumquantity)
{
	// for each partial fill, you will receive this event. A order can be filled multiple times.
	// fillquantity is the filled size referenced by execid
	// updateOrder() will always be called before this funciton is called 
	// full filled when orderquaqntity==cumquantity
	// partial filled when cumquantity < orderquantity

	char buf[1024];
	sprintf(buf, "order %ld-%d executed size %f price %f execid %s  serverorderid %s pos %f/%f\n", l1Order.orderID, l1Order.underlyingType,
		fillquantity, fillprice, execid.c_str(), serverorderid.c_str(), sym_pos, cur_pos);
	_log_->info(buf);

}

/**************************************
DO NOT TALK WITH ATSL1 DIRECTLY
USE ATSL2MANAGER TO PLACE,CHANGE, AND CANCEL ORDER

atsL2manager->

	void newOrder(std::int64_t symbolID, std::int64_t strategyID, std::int32_t accountID,
			std::int32_t direction, std::int32_t futureYear, std::int32_t futureMonth,
			std::int64_t orderID, std::int32_t underlyingType, double quantity,
			double price, double auxprice, std::string currency, std::int32_t buysell,
			std::int32_t orderType, std::string exchangeName, std::int32_t futureDay,
			std::int32_t pcFlag, std::int64_t parentChildKey, double range,
			std::int64_t baseTime, std::int32_t	 expireTime, std::string fixacc);
	void modifyOrder( std::int64_t symbolID, std::int64_t strategyID, std::int32_t accountID,
			std::int32_t direction, std::int32_t futureYear, std::int32_t futureMonth,
			std::int64_t orderID, std::int32_t underlyingType, double quantity,
			double price, double auxprice, std::int32_t	expireTime, std::string fixacc);
	void cancelOrder(std::int64_t symbolID, std::int64_t strategyID, std::int32_t accountID,
			std::int32_t direction, std::int32_t futureYear, std::int32_t futureMonth,
			std::int64_t orderID, std::int32_t underlyingType, std::string fixacc);

****************************************/

void
DBManager::handleOrderError(ErrorInfo ordererrorinfo)
{
	// when ats layer1 receive an order FIX message but cannot find related order in memory DB
	// this function is triggered
   
	char buf[1024];
	sprintf(buf,"order error\n");
	_log_->info(buf);
}
void
DBManager::handleNePosition(WarningInfo neposinfo)
{
	// this function is triggered when a ne position is detected
	char buf[1024];
	sprintf(buf,"order error\n");
	_log_->info(buf);
}
void
DBManager::handleGeneralError(WarningInfo uknown)
{
	//
	char buf[1024];
	sprintf(buf,"general error\n");
	_log_->info(buf);
}
void
DBManager::handleMaxPosition(WarningInfo maxposinfo)
{
	// when ats layer1 find a new order may cause over max position allowed
	// this function is triggered
	char buf[1024];
	sprintf(buf,"maxpos error\n");
	_log_->info(buf);
}

void
DBManager::handleOrderMismatch(WarningInfo misinfo)
{
	// when ats layter1 find FIX server return mismatch info about an order
	// such as quantity size different to memory db, this function is triggered
	char buf[1024];
	sprintf(buf,"mismatch error\n");
	_log_->info(buf);
}
void
DBManager::handleBadOrder(WarningInfo badinfo)
{
	// when ats layer1 detect an error in new order, this function is triggered.
	char buf[1024];
	sprintf(buf,"order %ld-%d has problem %s\n",badinfo._orderID,badinfo._underlyingType,badinfo._text.c_str());
	_log_->info(buf);
}

void
DBManager::handleSystemStatus(std::int32_t atsid, std::int32_t reportintv, std::int32_t status,
	std::int32_t messagequeuelen, std::int32_t memoryused, std::int32_t memoryusedprecent,
	std::int32_t fixClientStatus)
{
	// ATSLayer1 report to Layer2 periodically for
	// status: 0 (ready to configure) 		1 (ready to order)
	// queue len: message queue length (queue of received from Layer2)
	// memory usage (MB)
	// fix client status 
	//		FixClient_DisConnect{ 4003 };
	//		FixClient_Logout{ 4004 };
	// 		FixClient_Login{ 4005 };
	// 		FixClient_No_HB{ 4006 };  connected with server but no heartbeat received in last minute

}

} /* namespace ATS */
