#ifndef SC4_CISC4AUTOMATACONTROLLER_H
#define SC4_CISC4AUTOMATACONTROLLER_H
// cISC4AutomataController (IID 0x6A1857F8): 35 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include <vector>
#include "gzcom.h"

class cIGZString;
class cISC4Automaton;
class cISC4Occupant;
struct cS3DVector3;
template <class T> struct SC4Rect;
struct tBehaviorTemplate;
struct tControllerTemplate;
struct tControllerTime;

class cISC4AutomataController : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual uint32_t GetControllerType() const = 0;
	virtual cISC4Occupant *GetOccupant() const = 0;
	virtual const cIGZString &GetTemplateName() const = 0;
	virtual const tControllerTemplate *GetTemplate() const = 0;
	virtual float GetRadius() const = 0;
	virtual bool IsActive() const = 0;   // slot 10
	virtual void GetPosition(float *position) const = 0;
	virtual bool CheckFlag(int32_t flag) const = 0;
	virtual void SetFlag(int32_t flag, bool value) = 0;
	virtual void SetOccupant(cISC4Occupant *occupant) = 0;
	virtual void SetTemplate(const tControllerTemplate *controllerTemplate) = 0;
	virtual void SetAutomataGroups(const std::vector<uint32_t> &groups) = 0;
	virtual void SetPosition(const float *position) = 0;
	virtual void Activate(bool active) = 0;
	virtual void SetLifetime(float lifetime) = 0;
	virtual void GetOccupantBoundingBox(float *min, float *max) const = 0;   // slot 20
	virtual void GetBoundingBox(float *min, float *max) const = 0;
	virtual void GetLotFacingPoint(float *point) const = 0;
	virtual bool IsPointWithinRadius(const float *point, float *distance) = 0;
	virtual void CheckTimeOfDay(const tControllerTime &start, const tControllerTime &end) = 0;
	virtual void CheckEffectTriggers() = 0;
	virtual void NotifySourceDataChanged() = 0;
	virtual bool HandleViewChanged() = 0;
	virtual bool HandleStateTick(cISC4Automaton *automaton, uint32_t state, float elapsed) = 0;
	virtual bool HandleEnterState(cISC4Automaton *automaton, uint32_t state) = 0;
	virtual bool HandleExitState(cISC4Automaton *automaton, uint32_t state) = 0;   // slot 30
	virtual bool HandleRemoveAutomaton(cISC4Automaton *automaton) = 0;
	virtual const tBehaviorTemplate *GetBehaviorTemplate(float distance, const cS3DVector3 &position) const = 0;
	virtual bool IsFull() const = 0;
	virtual SC4Rect<uint8_t> &TractRect() = 0;
};

#endif
