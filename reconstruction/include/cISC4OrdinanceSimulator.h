#ifndef SC4_CISC4ORDINANCESIMULATOR_H
#define SC4_CISC4ORDINANCESIMULATOR_H
// cISC4OrdinanceSimulator: 26 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZString;
class cISC4Ordinance;

class cISC4OrdinanceSimulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool AddOrdinance(cISC4Ordinance &ordinance) = 0;
	virtual bool RemoveOrdinance(cISC4Ordinance &ordinance) = 0;
	virtual bool IsOrdinanceAvailable(uint32_t clsid) = 0;
	virtual bool IsOrdinanceOn(uint32_t clsid) = 0;
	virtual bool IsOrdinanceAvailableButOff(uint32_t clsid) = 0;
	virtual bool SetOrdinanceAvailable(uint32_t clsid, bool available) = 0;   // slot 10
	virtual uint32_t GetOrdinanceAvailableCount() = 0;
	virtual uint32_t GetOrdinanceAvailableArray(uint32_t *pCLSIDsOut, uint32_t &dwCountOut) = 0;
	virtual bool SetOrdinanceOn(uint32_t clsid, bool on) = 0;
	virtual uint32_t GetOrdinanceOnCount() = 0;
	virtual uint32_t GetOrdinanceOnArray(uint32_t *pCLSIDsOut, uint32_t &dwCountOut) = 0;
	virtual bool IsOrdinanceEnabled(uint32_t clsid) = 0;
	virtual bool SetOrdinanceEnabled(uint32_t clsid, bool enabled) = 0;
	virtual uint32_t GetOrdinanceIDArray(uint32_t *pCLSIDsOut, uint32_t &dwCountOut) = 0;
	virtual uint32_t GetOrdinanceIDByName(const cIGZString &name) = 0;
	virtual cISC4Ordinance *GetOrdinanceByID(uint32_t clsid) = 0;   // slot 20
	virtual cISC4Ordinance *GetOrdinanceByName(const cIGZString &name) = 0;
	virtual int64_t GetOrdinanceMonthlyExpense() = 0;
	virtual int64_t GetOrdinanceMonthlyIncome() = 0;
	virtual int64_t GetCumulativeOffset(uint32_t unknown1, uint32_t unknown2) = 0;
	virtual float GetCumulativeFactor(uint32_t unknown1, uint32_t unknown2) = 0;
};

#endif
