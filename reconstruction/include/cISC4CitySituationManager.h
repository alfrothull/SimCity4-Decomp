#ifndef SC4_CISC4CITYSITUATIONMANAGER_H
#define SC4_CISC4CITYSITUATIONMANAGER_H
// cISC4CitySituationManager: 34 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZMessageTarget2;
class cISC4Automaton;
class cISC4CitySituationAdvice;
class cISC4Occupant;
class cRZString;

class cISC4CitySituationManager : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual uint32_t GetMissionSuccessCount(uint32_t) const = 0;
	virtual cISC4CitySituationAdvice *GetActiveSituation() const = 0;
	virtual uint32_t GetCurrentStatus() const = 0;
	virtual cISC4Automaton *GetActiveAuto() = 0;
	virtual cISC4Occupant *GetCurrentTarget() const = 0;
	virtual uint32_t GetCurrentTargetIndex() const = 0;   // slot 10
	virtual uint32_t GetNumTargets() const = 0;
	virtual uint32_t GetNumTargetsRemaining() const = 0;
	virtual float GetCurrentTimeLimitSeconds() const = 0;
	virtual float GetCurrentSituationTime() const = 0;
	virtual float GetCurrentTimeRemainingSeconds() const = 0;
	virtual cRZString GetCurrentTargetName() const = 0;   // by value: a matched caller destroys the result
	virtual bool GetSituationAura(float &unknown1, float &unknown2) = 0;
	virtual bool GetSituationMoney(int64_t &value) = 0;
	virtual bool IsSituationAvailable(cISC4Occupant *pOccupant) const = 0;   // slot 20
	virtual bool IsSituationAvailable(uint32_t guid) const = 0;   // slot 19
	virtual bool InitiateSituationByGuid(uint32_t sessionID, bool unknown2, uint32_t unknown3) = 0;
	virtual bool InitiateSituationForOccupant(cISC4Occupant *unknown1, cISC4CitySituationAdvice *unknown2) = 0;
	virtual bool InitiateSituationByAutomataGroup(uint32_t unknown1, bool unknown2, bool unknown3) = 0;
	virtual void StartJoyride(cISC4Automaton *unknown1, bool unknown2, cIGZMessageTarget2 *unknown3) = 0;
	virtual void TreatAutomatonAsGroup(cISC4Automaton *pAutomaton, uint32_t occupantGroup) = 0;
	virtual void SetMaxCSI(uint8_t value) = 0;
	virtual uint8_t GetMaxCSI() const = 0;
	virtual uint32_t GetTrackedAutomataCount() = 0;
	virtual void SetCSIVisible(bool visible) = 0;
	virtual bool GetCSIVisible() const = 0;   // slot 30
	virtual bool HandleTuningParametersChanged() = 0;
	virtual bool CountdownIsInProgress() const = 0;
	virtual void ResetTutorials() = 0;
};

#endif
