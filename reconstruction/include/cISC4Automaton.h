#ifndef SC4_CISC4AUTOMATON_H
#define SC4_CISC4AUTOMATON_H
// cISC4Automaton (IID 0xA9B40F05): 70 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 15 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

struct cGZPersistResourceKey;
class cIGZMessageTarget2;
class cISC4AutomataController;
class cISC4Occupant;
class cRZString;
struct cS3DTransform;
struct cS3DVector3;
class tAutomataState;
struct tBehaviorTemplate;

class cISC4Automaton : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cISC4Occupant *AsOccupant() const = 0;   // slot 6
	virtual cISC4Occupant *AsOccupant() = 0;   // slot 5
	virtual void GetPosition(cS3DVector3 &position) = 0;
	virtual void SetPosition(const cS3DVector3 &position) = 0;
	virtual void SetVisible(bool visible) = 0;
	virtual void SetDestination(const cS3DVector3 &destination) = 0;   // slot 10
	virtual void GetDestination(cS3DVector3 &destination) = 0;
	virtual bool GetTransform(cS3DTransform &transform) = 0;
	virtual void Remove(bool param_1) = 0;
	virtual void SetOrientation(const cS3DVector3 &orientation) = 0;
	virtual bool GetOrientation(cS3DVector3 &orientation) = 0;
	virtual void MoveTo(const cS3DVector3 *param_1, const cS3DVector3 *param_2) = 0;
	virtual float GetRadius() const = 0;
	virtual bool GetDisabled() const = 0;
	virtual bool PlayAnim(const cGZPersistResourceKey &key) = 0;   // slot 20
	virtual bool PlayAnim(uint32_t instanceOffset) = 0;   // slot 19
	virtual bool PlayAnimByName(const cRZString &name) = 0;
	virtual bool AttachAnim(const cGZPersistResourceKey &key, uint32_t playMode, bool param_3, float param_4) = 0;
	virtual uint16_t GetCallNumber() const = 0;
	virtual void SetCallNumber(uint16_t value) = 0;
	virtual void SetDispatchState(uint32_t value) = 0;
	virtual uint32_t GetDispatchState() const = 0;
	virtual uint32_t GetDispatchInfoID() const = 0;
	virtual void SetDispatchInfoID(uint32_t id) = 0;
	virtual void ReturnToSourceOccupant() = 0;
	virtual void SetAutomataFlag(int32_t flag, bool value) = 0;   // slot 30
	virtual bool CheckAutomataFlag(int32_t flag) const = 0;
	virtual float GetOpacity() const = 0;
	virtual void SetOpacity(float param_1, float param_2) = 0;
	virtual float GetCurrentSpeed() const = 0;
	virtual float GetDefaultSpeed() const = 0;
	virtual void SetSpeed(float param_1, float param_2) = 0;
	virtual float GetMaxSpeed() const = 0;
	virtual float GetActualSpeed() const = 0;
	virtual void AddCallback(cIGZMessageTarget2 *param_1) = 0;
	virtual void RemoveCallback(cIGZMessageTarget2 *param_1) = 0;   // slot 40
	virtual void AddRegEffect(const cRZString &param_1, const cRZString &param_2) = 0;
	virtual void *FindRegEffect(const cRZString &param_1) = 0;
	virtual void RemoveRegEffect(const cRZString &param_1) = 0;
	virtual bool StartNamedEffects(const cRZString &param_1, int32_t param_2, bool param_3) = 0;
	virtual void StopNamedEffects(const cRZString &param_1, int32_t param_2) = 0;
	virtual void ToggleNamedEffects(const cRZString &param_1, int32_t param_2, bool param_3) = 0;
	virtual void RecreateNamedEffects(const cRZString &param_1, int32_t param_2, bool param_3) = 0;
	virtual cISC4Automaton *GetLeader() const = 0;
	virtual void SetLeader(cISC4Automaton *param_1) = 0;
	virtual cISC4Automaton *FindDrivingAutomaton() = 0;   // slot 50
	virtual bool SetState(uint32_t param_1, cISC4AutomataController *param_2, float param_3, bool param_4, uint32_t param_5, uint32_t param_6, const tBehaviorTemplate *param_7) = 0;
	virtual bool PushState(uint32_t param_1, cISC4AutomataController *param_2, float param_3, bool param_4, uint32_t param_5, uint32_t param_6, const tBehaviorTemplate *param_7) = 0;
	virtual bool PopState() = 0;
	virtual bool SetBehavior(const tBehaviorTemplate *param_1, cISC4AutomataController *param_2) = 0;
	virtual bool PushBehavior(const tBehaviorTemplate *param_1, cISC4AutomataController *param_2) = 0;
	virtual tAutomataState *GetState() = 0;
	virtual tAutomataState *FindState(uint32_t param_1) = 0;
	virtual tAutomataState *PrevState(const tAutomataState *param_1) = 0;
	virtual tBehaviorTemplate *GetBehavior() = 0;
	virtual bool HandlePlayerDriveCommand(int32_t param_1, bool param_2) = 0;   // slot 60
	virtual bool StartSFX(uint32_t param_1) = 0;
	virtual bool StopSFX(uint32_t param_1) = 0;
	virtual uint8_t GetPriority() = 0;
	virtual void SetPriority(uint8_t priority) = 0;
	virtual bool HandleCollision(cISC4Automaton *param_1, const cS3DVector3 &param_2) = 0;
	virtual void GetCollidePosition(cS3DVector3 &param_1) = 0;
	virtual uint32_t GetAutomataGroup() = 0;
	virtual void RegisterInGameDataRegistry() = 0;
	virtual void UnregisterInGameDataRegistry() = 0;
};

#endif
