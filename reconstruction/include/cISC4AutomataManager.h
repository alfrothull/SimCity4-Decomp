#ifndef SC4_CISC4AUTOMATAMANAGER_H
#define SC4_CISC4AUTOMATAMANAGER_H
// cISC4AutomataManager: 38 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 14 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <vector>
#include "gzcom.h"

struct cGZPersistResourceKey;
class cIGZMessageTarget2;
class cISC4Automaton;
struct cS3DVector3;
template <class T> struct SC4Rect;

class cISC4AutomataManager : public cIGZUnknown
{
public:
	class tDispatchLocation;
	class tExemplarData;

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool Activate(bool unknown1) = 0;
	virtual bool IsActive() const = 0;
	virtual bool AddAutomaton(cISC4Automaton *unknown1) = 0;
	virtual bool RemoveAutomaton(cISC4Automaton *unknown1, bool unknown2) = 0;
	virtual void Pause() = 0;
	virtual void Resume() = 0;   // slot 10
	virtual bool IsPaused() const = 0;
	virtual uint32_t GetAutomataCount() const = 0;
	virtual bool IsDrivingMode() const = 0;
	virtual uint32_t GetMinZoom() const = 0;
	virtual cISC4Automaton *CreateAutomaton(uint32_t unknown1, const cS3DVector3 &unknown2, uint32_t unknown3, const cGZPersistResourceKey &unknown4, cIGZMessageTarget2 *unknown5, uint8_t unknown6, const cS3DVector3 *unknown7) = 0;
	virtual bool GetRandomCreationPoint(uint32_t unknown1, const cS3DVector3 &unknown2, float unknown3, float unknown4, cS3DVector3 &unknown5, uint32_t unknown6, cS3DVector3 *unknown7) = 0;
	virtual bool Dispatch(cISC4Automaton *unknown1, const tDispatchLocation &unknown2, tDispatchLocation *unknown3, uint32_t unknown4, uint8_t unknown5, const cGZPersistResourceKey &unknown6, uint8_t unknown7) = 0;   // slot 18
	virtual bool Dispatch(cISC4Automaton *unknown1, const tDispatchLocation &unknown2, tDispatchLocation *unknown3, uint32_t unknown4, uint8_t unknown5) = 0;   // slot 17
	virtual bool TranslateDispatchLocation(const tDispatchLocation &unknown1, SC4Rect<int32_t> &unknown2) = 0;   // slot 20
	virtual bool TranslateDispatchLocation(const tDispatchLocation &unknown1, cS3DVector3 &unknown2) = 0;   // slot 19
	virtual bool ChaseAutomaton(cISC4Automaton *unknown1, cISC4Automaton *unknown2) = 0;   // slot 22
	virtual bool ChaseAutomaton(uint32_t unknown1, float unknown2, cISC4Automaton *unknown3, bool unknown4) = 0;   // slot 21
	virtual void SetMaxCount(int32_t count) = 0;
	virtual bool HandleTuningParametersChanged() = 0;
	virtual tExemplarData *ChooseRandomExemplar(uint32_t unknown1, int32_t unknown2, int32_t unknown3, int32_t unknown4) = 0;
	virtual tExemplarData *ChooseRandomExemplarByFilter(uint32_t unknown1, uint32_t unknown2, uint32_t unknown3, uint32_t unknown4, uint32_t unknown5) = 0;
	virtual tExemplarData *ChooseExemplarByCrimeType(uint32_t unknown1, uint32_t unknown2, int32_t unknown3) = 0;
	virtual std::vector<tExemplarData> &GetExemplarData() = 0;
	virtual void *GetExemplarDataMap() = 0;
	virtual bool CanCreateGroup(uint32_t id) const = 0;   // slot 30
	virtual bool TrackAutomataGroupInstances(uint32_t unknown1, bool unknown2) = 0;
	virtual bool GetInstancesOfGroup(uint32_t unknown1, void *&hash_set) const = 0;
	virtual void ReleaseAutomatonSet(void *hash_set) = 0;
	virtual void SetCameraFollow(cISC4Automaton *unknown1) = 0;
	virtual bool IsCameraFollowUpdating() const = 0;
	virtual uint32_t GetSourceBuildingCount(uint32_t unknown1) const = 0;
	virtual uint32_t GetSourceBuildingCountForAutomataGroup(uint32_t unknown1) const = 0;
};

#endif
