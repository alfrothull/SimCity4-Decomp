#ifndef SC4_CISC4AUTOMATACONTROLLERMANAGER_H
#define SC4_CISC4AUTOMATACONTROLLERMANAGER_H
// cISC4AutomataControllerManager: 25 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 23 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <list>
#include "gzcom.h"

class cISC4AutomataController;
class cISC4NetworkOccupant;
class cISC4Occupant;
class cRZString;
struct cS3DVector3;
struct tControllerTemplate;
struct tControllerTime;

class cISC4AutomataControllerManager : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cISC4AutomataController *AddControllerFromTemplateName(cISC4Occupant *unknown1, const cRZString &unknown2, const float *position) = 0;
	virtual cISC4AutomataController *AddControllerFromTemplate(cISC4Occupant *unknown1, tControllerTemplate *unknown2, const float *position) = 0;
	virtual bool RemoveController(cISC4Occupant *unknown1, const cRZString &unknown2) = 0;   // slot 8
	virtual bool RemoveController(cISC4AutomataController *unknown1) = 0;   // slot 7
	virtual bool AddControllersFromOccupantGroup(const cRZString &unknown1, cISC4Occupant *unknown2, float *unknown3) = 0;   // slot 10
	virtual bool AddControllersFromOccupantGroup(uint32_t unknown1, cISC4Occupant *unknown2, float *unknown3) = 0;   // slot 9
	virtual bool RemoveControllersFromOccupantGroup(const cRZString &unknown1, cISC4Occupant *unknown2) = 0;   // slot 12
	virtual bool RemoveControllersFromOccupantGroup(uint32_t unknown1, cISC4Occupant *unknown2) = 0;   // slot 11
	virtual bool AddControllers(cISC4Occupant *unknown1) = 0;
	virtual bool RemoveControllers(cISC4Occupant *unknown1) = 0;
	virtual bool MoveControllers(cISC4Occupant *unknown1) = 0;
	virtual bool MoveController(cISC4AutomataController *unknown1) = 0;
	virtual cISC4AutomataController *GetController(cISC4Occupant *unknown1, const cRZString &unknown2) = 0;   // slot 19
	virtual cISC4AutomataController *GetController(cISC4Occupant *unknown1, tControllerTemplate *unknown2) = 0;   // slot 18
	virtual cISC4AutomataController *GetController(cS3DVector3 position, const cRZString &unknown2, float unknown3) = 0;   // slot 17; 0x00516410 pops 20 bytes: a vector by value
	virtual bool GetRelevantControllersByWorldPos(float x, float z, uint32_t controllerType, std::list<cISC4AutomataController *> &list) = 0;   // slot 20
	virtual void ReleaseControllerList(std::list<cISC4AutomataController *> &list) = 0;
	virtual cISC4AutomataController *GetCompositeAttractionEffect(cISC4Occupant *unknown1, const cS3DVector3 &unknown2, float *unknown3, float *unknown4) = 0;
	virtual float GetCompositeAttractionCommotion(cISC4NetworkOccupant *unknown1) = 0;
	virtual tControllerTime *GetControllerTime() const = 0;
};

#endif
