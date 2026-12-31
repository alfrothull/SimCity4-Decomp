#ifndef SC4_CISC4SIMULATOR_H
#define SC4_CISC4SIMULATOR_H
// cISC4Simulator: 34 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 13, 24, 26, 30, 31, 33 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <vector>
#include "gzcom.h"

class cIGZDate;
class cIGZMessageTarget2;
class cIGZString;
class cRZString;

class cISC4Simulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool GetSimStartDate(cIGZDate &sDate) = 0;
	virtual cIGZDate *GetSimDate() = 0;   // slot 7
	virtual void GetSimDate(uint32_t *year, uint32_t *month, uint32_t *day, uint32_t *dayOfYear, uint32_t *weekDay) = 0;   // slot 6
	virtual int32_t GetSimDateNumber() = 0;
	virtual bool Pause() = 0;
	virtual bool HiddenPause() = 0;   // slot 10
	virtual bool EmergencyPause() = 0;
	virtual bool Resume() = 0;
	virtual void HiddenResume() = 0;
	virtual bool EmergencyResume() = 0;
	virtual bool IsPaused() = 0;
	virtual bool IsHiddenPaused() = 0;
	virtual bool IsEmergencyPaused() = 0;
	virtual bool IsAnyPaused() = 0;
	virtual bool AddAgent(cIGZMessageTarget2 *pAgent, int32_t agentType, const cIGZString &szAgentName, int32_t flags) = 0;
	virtual bool RemoveAgent(cIGZMessageTarget2 *pAgent, int32_t agentType) = 0;   // slot 21
	virtual bool RemoveAgent(cIGZMessageTarget2 *pAgent) = 0;   // slot 20
	virtual bool RemoveAllAgents() = 0;   // slot 23
	virtual bool RemoveAllAgents(int32_t agentType) = 0;   // slot 22
	virtual void EnumerateAgentsByName(std::vector<cRZString> &sAgents) = 0;
	virtual bool GetAgentEnabled(const cIGZString &szAgentName) = 0;
	virtual void SetAgentEnabled(const cIGZString &szAgentName, bool bEnabled) = 0;
	virtual int32_t GetSimSpeed() = 0;
	virtual bool SetSimSpeed(int32_t lSpeed) = 0;
	virtual int32_t GetSimTime() = 0;
	virtual void SetSimTime(int32_t lTime) = 0;   // slot 30
	virtual void SetMaxMillisecondsPerTick(uint32_t dwTime) = 0;
	virtual float GetAnimationTimeDilation() = 0;
	virtual void SetCityEstablished(bool bEstablished) = 0;
};

#endif
