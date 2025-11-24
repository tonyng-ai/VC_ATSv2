/*
 * DBManager.h
 *
 *  Created on: Apr 21, 2020
 *      Author: JX
 */

#ifndef SRC_DB_DBMANAGER_H_
#define SRC_DB_DBMANAGER_H_

#include "../ODBC/StarODBC.h"

#include <vector>

#include "SysInfo.h"
#include "OrderInfo.h"
#include "fixserverinfo.h"
#include "TradeUnitInfo.h"
#include "ErrorInfo.h"
#include "WarningInfo.h"


namespace ATS {

class Manager;
class L1Order;

class DBManager {
public:
	ODBC_Class DB;
	DBManager();

	Manager* atsL2manager;

	void initDB(std::int32_t atsL2ID);
	//Init DB query, No worker threads
	SysInfo querySysInfo(std::int32_t atsID);
	FixServerInfo queryFixServerInfo(std::int32_t atsID);
	std::vector<TradeUnitInfo> queryTradeUnit(std::int32_t atsID);
	std::vector<OrderInfo> queryPendingOrder(std::int32_t atsID);
	//worker threads to call regarding function like:updateorder
	//   create a empty vector 
	std::vector<OrderInfo> queryNewOrder(std::int32_t atsID, std::int32_t underlying_type);
	std::vector<OrderInfo> queryChangeOrder(std::int32_t atsID, std::int32_t underlying_type, std::int64_t orderid);
	std::vector<OrderInfo> queryCancelOrder(std::int32_t atsID, std::int32_t underlying_type, std::int64_t orderid);
	//
	void updateOrderStatus(L1Order& l1Order, std::int32_t status, std::string message);	// 2024-02-15

	void updateLastSTP(std::int64_t symbolID, std::int64_t strategyID, std::int32_t accountID,
		std::int32_t underlying_type, std::int64_t stp_order_id,
		std::int64_t strategyid, std::int64_t symbolid, std::int32_t accountid,
		std::int32_t direction, std::int32_t year, std::int32_t month, std::int64_t laststp);

	void updateOrder(L1Order& l1Order, double avgprice, double cumquantity);

	void updateOrderExec(L1Order& l1Order,
		double fillquantity, double fillprice, std::string serverorderid, std::string execid,
		double sym_pos, double cur_pos,
		double orderquantity, double avgprice, double cumquantity);

	void handleOrderError(ErrorInfo ordererrorinfo);

	void handleNePosition(WarningInfo neposinfo);
	void handleGeneralError(WarningInfo uknown);
	void handleMaxPosition(WarningInfo maxposinfo);
	void handleOrderMismatch(WarningInfo misinfo);
	void handleBadOrder(WarningInfo badinfo);

	void handleSystemStatus(std::int32_t atsid, std::int32_t reportintv, std::int32_t status,
		std::int32_t messagequeuelen, std::int32_t memoryused, std::int32_t memoryusedprecent,
		std::int32_t fixClientStatus);
};

} /* namespace ATS */

#endif /* SRC_DB_DBMANAGER_H_ */
