#ifndef SC4_CISC4AUTOMATASCRIPTSYSTEM_H
#define SC4_CISC4AUTOMATASCRIPTSYSTEM_H
// cISC4AutomataScriptSystem: 19 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <list>
#include "gzcom.h"

class cRZString;
class cSC4OccupantGroupTemplate;
struct tControllerTemplate;

class cISC4AutomataScriptSystem : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual void *GetAutomataGroupMap() const = 0;
	virtual uint32_t GetAutomataGroup(const cRZString &param_1) = 0;   // slot 7
	virtual uint32_t GetAutomataGroup(uint32_t group) = 0;   // slot 6
	virtual void *GetOccupantGroupNameMap() const = 0;
	virtual void *GetOccupantGroupIDMap() const = 0;
	virtual std::list<cSC4OccupantGroupTemplate *> &GetSpecialFilterOccupantGroups() const = 0;   // slot 10
	virtual uint32_t GetOccupantGroup(const cRZString &param_1) = 0;   // slot 12
	virtual uint32_t GetOccupantGroup(uint32_t param_1) = 0;   // slot 11
	virtual void *CreateOccupantGroup(const cRZString &param_1, uint32_t param_2, bool param_3) = 0;
	virtual int32_t GetDriveCommand(uint32_t param_1) const = 0;
	virtual void *GetControllerTemplateMap() const = 0;
	virtual tControllerTemplate *CreateControllerTemplate(const cRZString &param_1, uint32_t param_2) = 0;
	virtual tControllerTemplate *GetControllerTemplate(const cRZString &param_1) = 0;
	virtual std::list<uint32_t> &GetTrackBuildingGroups() const = 0;
};

#endif
