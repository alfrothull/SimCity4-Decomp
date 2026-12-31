#ifndef SC4_CISC4HISTORYWAREHOUSE_H
#define SC4_CISC4HISTORYWAREHOUSE_H
// cISC4HistoryWarehouse: 14 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZDate;

class cISC4HistoryWarehouse : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool GetCount(uint32_t dwHistoryType, const cIGZDate &sStartDate, const cIGZDate &sEndDate, float &fUnknown) = 0;
	virtual bool GetTrend(uint32_t dwHistoryType, const cIGZDate &sStartDate, const cIGZDate &sEndDate, float &fM, float &fB) = 0;
	virtual bool GetMinMaxAverage(uint32_t dwHistoryType, const cIGZDate &sStartDate, const cIGZDate &sEndDate, float &fMin, float &fMax, float &fAvg) = 0;
	virtual bool GetPoint(uint32_t dwHistoryType, const cIGZDate &sDate, float &fValue) = 0;
	virtual bool Coalesce(uint32_t dwHistoryType, const cIGZDate &sDate1, const cIGZDate &sDate2, int32_t lUnknown) = 0;
	virtual bool Dispose(uint32_t dwHistoryType, const cIGZDate &sStartDate, const cIGZDate &sEndDate) = 0;   // slot 11
	virtual bool Dispose(uint32_t dwHistoryType) = 0;   // slot 10
	virtual bool RecordHistoryData(uint32_t dwHistoryType, int32_t lValue) = 0;
	virtual bool SetHistoryDataQueueLength(uint32_t dwHistoryType, uint32_t dwQueueLength) = 0;
};

#endif
