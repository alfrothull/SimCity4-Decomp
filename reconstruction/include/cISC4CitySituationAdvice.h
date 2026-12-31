#ifndef SC4_CISC4CITYSITUATIONADVICE_H
#define SC4_CISC4CITYSITUATIONADVICE_H
// cISC4CitySituationAdvice (IID 0x6BEB1E8A): 56 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include <list>
#include <vector>
#include "gzcom.h"

class cIGZString;
class cISC4Advice;
class cISC4Automaton;
class cRZString;
class SC4Percentage;
template <class T> struct SC4Point;
template <class T> struct SC4Rect;

class cISC4CitySituationAdvice : public cIGZUnknown
{
public:
	virtual cISC4Advice *AsAdvice() = 0;   // slot 3
	virtual uint32_t GetSuccessCondition() const = 0;
	virtual bool GetSuccessConditionText(cIGZString &text) const = 0;
	virtual float GetTimeLimit() const = 0;
	virtual float GetSuccessDistance() const = 0;
	virtual float GetMinTargetDistance() const = 0;
	virtual float GetMaxTargetDistance() const = 0;
	virtual float GetSuccessTimeout() const = 0;   // slot 10
	virtual float GetDelayAfterDisabled() const = 0;
	virtual std::vector<uint32_t> *GetAutomataGroups() const = 0;
	virtual std::vector<uint32_t> *GetTargetGroups() const = 0;
	virtual int32_t GetSituationFlags() const = 0;
	virtual bool CheckSituationFlag(int32_t flags) const = 0;
	virtual std::vector<uint32_t> *GetTargetSequence() const = 0;
	virtual bool HasTargetSequence() const = 0;
	virtual std::vector<uint32_t> *GetEvadeList() const = 0;
	virtual bool HasEvadeList() const = 0;
	virtual float GetEvadeDistance() const = 0;   // slot 20
	virtual float GetEvadeTimeout() const = 0;
	virtual cIGZString *GetSuccessText() const = 0;
	virtual cIGZString *GetFailureText() const = 0;
	virtual cIGZString *GetProgressText(uint16_t unknown1) const = 0;
	virtual uint32_t GetSituationImageId() const = 0;
	virtual uint32_t GetSuccessImageId() const = 0;
	virtual uint32_t GetSuccessMood() const = 0;
	virtual uint32_t GetFailureImageId() const = 0;
	virtual uint32_t GetFailureMood() const = 0;
	virtual int32_t GetScriptTableRef() const = 0;   // slot 30
	virtual uint32_t GetEvilTwinGuid() const = 0;
	virtual uint32_t GetRewardGuid() const = 0;
	virtual cIGZString *GetRewardProgressText() const = 0;
	virtual cIGZString *GetRewardUnlockedText() const = 0;
	virtual uint32_t GetRewardUnlockedImageId() const = 0;
	virtual int32_t GetCoverageType() const = 0;
	virtual int32_t GetCoverageZone() const = 0;
	virtual uint32_t GetCoverageOccupantGroup() const = 0;
	virtual uint32_t GetCoverageNetworkType() = 0;
	virtual SC4Rect<int16_t> *GetCoverageRect() const = 0;   // slot 40
	virtual std::list<SC4Point<uint16_t> > *GetCellCoverageList() const = 0;
	virtual uint32_t GetCoverageCellsMin() const = 0;
	virtual uint32_t GetCoverageCellsMax() const = 0;
	virtual uint32_t GetCoverageSuccessCount() = 0;
	virtual SC4Percentage GetCoverageSuccessPct() const = 0;
	virtual bool GetSuccessAura(float &radius, float &magnitude) const = 0;
	virtual bool GetSuccessEffectName(cRZString &text) const = 0;
	virtual bool GetSuccessMoney(int64_t &value) const = 0;
	virtual bool GetFailureAura(float &radius, float &magnitude) = 0;
	virtual bool GetFailureEffectName(cRZString &text) = 0;   // slot 50
	virtual bool GetFailureMoney(int64_t &value) const = 0;
	virtual float GetActiveRadius() const = 0;
	virtual bool IsAutomatonRelevant(cISC4Automaton *pAutomaton) const = 0;
	virtual bool IsGroupRelevant(const std::vector<uint32_t> &groups) const = 0;
	virtual void UpdateSituationFields() = 0;
};

#endif
