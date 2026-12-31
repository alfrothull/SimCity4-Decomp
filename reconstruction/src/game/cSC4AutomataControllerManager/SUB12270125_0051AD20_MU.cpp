#include <algorithm>
#include <hash_map>
#include <list>
#include <vector>
#include <string>
// codegen-only: the original constructors store only cRZString's own vtable; with either plain base
// (cIGZUnknown or cIGZString) cl adds a store of the base vtable (both plain forms tested)
#define GZ_UNKNOWN_NOVTABLE
#include "gzcom.h"
#include "cRZString.h"
#include "cS3DVector3.h"
#include "cIGZCOM.h"
#include "cISC4City.h"
#include "cISC4LotManager.h"
#include "cISC4Occupant.h"

cIGZCOM *RZGetFramework();   // 0x0090DDF1

extern float kDefaultCoordinate_0051AD20;   // 0x00B227CC

struct cISC4Lot;

extern cISC4City *gCity_0051AD20;   // 0x00B43CEC

struct tControllerTemplate_0051AD20
{
	char pad_0x00[0x1c];
	uint32_t clsid;		  // +0x1c
	char pad_0x20[0x38];
	uint8_t flags;		   // +0x58
	char pad_0x59[3];
	float radius;			// +0x5c
};

class cSC4AutomataController_0051AD20
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();										 // +0x0c
	virtual void vfn_0x10_0051AD20(); virtual void vfn_0x14_0051AD20(); virtual void vfn_0x18_0051AD20(); virtual void vfn_0x1c_0051AD20();
	virtual tControllerTemplate_0051AD20 *GetTemplate();				  // +0x20
	virtual void vfn_0x24_0051AD20(); virtual void vfn_0x28_0051AD20(); virtual void vfn_0x2c_0051AD20(); virtual void vfn_0x30_0051AD20(); virtual void vfn_0x34_0051AD20();
	virtual void SetOccupant(cISC4Occupant *occupant);		   // +0x38
	virtual void SetTemplate(tControllerTemplate_0051AD20 *t);			// +0x3c
	virtual void vfn_0x40_0051AD20();
	virtual void SetPosition(const cS3DVector3 *pos);			// +0x44
};

typedef std::list<cSC4AutomataController_0051AD20 *> ControllerList_0051AD20;

struct sBounds_0051AD20 { uint8_t x0, z0, x1, z1; };

class cSC4ControllerGrid_0051AD20
{
public:
	std::vector<ControllerList_0051AD20> cells;  // +0x00
	uint8_t width;			   // +0x0c
	uint8_t height;			  // +0x0d
	uint8_t shift;			   // +0x0e
	void GetBounds(const cS3DVector3 *pos, float radius, sBounds_0051AD20 *out);   // 0x515400
	void AddController(cSC4AutomataController_0051AD20 *c);					   // 0x517a90
	ControllerList_0051AD20 &GetCell(uint8_t x, uint8_t z)
	{
		x = std::min(x, (uint8_t)(width - 1));
		z = std::min(z, (uint8_t)(height - 1));
		return cells[(x << shift) + z];
	}
};

enum { kGZIID_cISC4AutomataController = 0x6a1857f8 };

struct OccupantHash_0051AD20
{
	size_t operator()(const cISC4Occupant *occupant) const { return reinterpret_cast<size_t>(occupant); }
};
typedef std::hash_map<cISC4Occupant *, ControllerList_0051AD20, OccupantHash_0051AD20> ControllerMap_0051AD20;

class cSC4AutomataControllerManager_0051AD20
{
public:
	cSC4AutomataController_0051AD20 *AddControllerFromTemplate(cISC4Occupant *occupant, tControllerTemplate_0051AD20 *controllerTemplate, const cS3DVector3 *position);

	char pad_0x00[0x1c];                // TODO(layout): not used here
	cSC4ControllerGrid_0051AD20 grid;            // +0x1c
	char pad_0x2c[0x58 - 0x2c];         // TODO(layout): not used here
	ControllerMap_0051AD20 controllers;          // +0x58
};

#pragma code_seg(".text$0051AD20")
cSC4AutomataController_0051AD20 *cSC4AutomataControllerManager_0051AD20::AddControllerFromTemplate(cISC4Occupant *occupant, tControllerTemplate_0051AD20 *controllerTemplate, const cS3DVector3 *position)
{
	cISC4LotManager *occupantManager = gCity_0051AD20->GetLotManager();
	cSC4AutomataController_0051AD20 *controller = 0;
	if (controllerTemplate)
	{
		if (!(controllerTemplate->flags & 0x40))
		{
			cISC4Lot *type = occupant ? occupantManager->GetOccupantLot(occupant) : 0;
			if (type)
			{
				ControllerMap_0051AD20::iterator group;
				for (group = controllers.begin(); group != controllers.end(); ++group)
				{
					cISC4Occupant *other = (*group).first;
					if ((other ? occupantManager->GetOccupantLot(other) : 0) == type)
					{
						ControllerList_0051AD20 &list = (*group).second;
						for (ControllerList_0051AD20::iterator it = list.begin(); it != list.end(); ++it)
						{
							if ((*it)->GetTemplate() == controllerTemplate)
								return 0;
						}
					}
				}
			}
		}
		if (controllerTemplate->radius >= 1.0f)
		{
			cS3DVector3 center(kDefaultCoordinate_0051AD20);
			if (occupant)
				occupant->GetPosition(&center);
			else
				center = *position;
			bool found = false;
			sBounds_0051AD20 bounds;
			grid.GetBounds(&center, controllerTemplate->radius, &bounds);
			for (uint8_t z = bounds.z0; z <= bounds.z1; z++)
			{
				for (uint8_t x = bounds.x0; x <= bounds.x1; x++)
				{
					ControllerList_0051AD20 &cell = grid.GetCell(x, z);
					for (ControllerList_0051AD20::iterator it = cell.begin(); it != cell.end(); ++it)
					{
						if (*it && (*it)->GetTemplate() == controllerTemplate)
						{
							found = true;
							break;
						}
					}
				}
			}
			if (found)
				return 0;
		}
	}
	if (RZGetFramework()->GetClassObject(controllerTemplate->clsid, kGZIID_cISC4AutomataController, (void **)&controller))
	{
		ControllerMap_0051AD20::iterator group = controllers.find(occupant);
		if (group == controllers.end())
		{
			std::pair<ControllerMap_0051AD20::iterator, bool> result = controllers.insert(ControllerMap_0051AD20::value_type(occupant, ControllerList_0051AD20()));
			if (result.second)
			{
				if (occupant)
					occupant->AddRef();
				group = result.first;
			}
			else
			{
				cRZString message;
				message.Sprintf("Could not create a attractor list entry for occupant 0x%x!", occupant);
				controller->Release();
				return 0;
			}
		}
		(*group).second.push_back(controller);
		if (occupant)
			controller->SetOccupant(occupant);
		else if (position)
			controller->SetPosition(position);
		controller->SetTemplate(controllerTemplate);
		controller->Init();
		grid.AddController(controller);
	}
	else
	{
		cRZString message;
		message.Sprintf("Couldn't create automata controller of class ID 0x%x!", controllerTemplate->clsid);
	}
	return controller;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
