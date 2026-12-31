#include <hash_map>
#include <list>
#include "cRZString.h"
#include "cIGZMessageServer2.h"
#include "cISC4Occupant.h"

class cSC4AutomataController_0051A530 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;                       // +0x10
	virtual uint32_t GetControllerType_0051A530() const = 0;
	virtual cISC4Occupant *GetOccupant_0051A530() const = 0;
	virtual const cRZString &GetTemplateName() const = 0;   // +0x1c
};

class cIGZMessage2Standard_0051A530 : public cIGZUnknown
{
public:
	virtual uint32_t GetType_0051A530() = 0;
	virtual void vfn_0x10_0051A530() = 0;
	virtual void SetType(uint32_t type) = 0;           // +0x14
	virtual void vfn_0x18_0051A530() = 0;
	virtual void vfn_0x1c_0051A530() = 0;
	virtual void vfn_0x20_0051A530() = 0;
	virtual void vfn_0x24_0051A530() = 0;
	virtual void vfn_0x28_0051A530() = 0;
	virtual void vfn_0x2c_0051A530() = 0;
	virtual void SetVoid1(void *data) = 0;             // +0x30
};

class cIGZMessage2 : public cIGZMessage2Standard_0051A530
{
public:
	cIGZMessage2();
	static void *operator new(size_t size);
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t GetType_0051A530();
	virtual void vfn_0x10_0051A530();
	virtual void SetType(uint32_t type);
	virtual void vfn_0x18_0051A530();
	virtual void vfn_0x1c_0051A530();
	virtual void vfn_0x20_0051A530();
	virtual void vfn_0x24_0051A530();
	virtual void vfn_0x28_0051A530();
	virtual void vfn_0x2c_0051A530();
	virtual void SetVoid1(void *data);

private:
	char pad_0x04[0x28];
};

extern cIGZMessageServer2 *gMessageServer2_0051A530;

class cSC4ControllerGrid_0051A530
{
public:
	void RemoveController(cSC4AutomataController_0051A530 *controller);
	char pad_0x00[0x10];
};

struct cControllerCell_0051A530
{
	void Clear();                                      // 0x00517010
	int state[8];
	bool relevant;                                     // +0x20
};

class cSC4AutomataControllerManager_0051A530 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0051A530();
	virtual void vfn_0x10_0051A530();
	virtual void vfn_0x14_0051A530();
	virtual void vfn_0x18_0051A530();
	virtual void vfn_0x1c_0051A530();
	virtual bool RemoveController(cISC4Occupant *occupant, const cRZString &name);   // slot 8

private:
	typedef std::list<cSC4AutomataController_0051A530 *> ControllerList_0051A530;
	typedef std::hash_map<uint32_t, ControllerList_0051A530> ControllerMap_0051A530;
	typedef std::hash_map<uint32_t, cControllerCell_0051A530> CellMap_0051A530;

	char pad_0x04[0x18];                               // TODO(layout): not used here
	cSC4ControllerGrid_0051A530 grid;                           // +0x1c
	char pad_0x2c[0x2c];                               // TODO(layout): not used here
	ControllerMap_0051A530 controllers;                         // +0x58
	CellMap_0051A530 cells;                                     // +0x6c
};

#pragma code_seg(".text$0051A530")
bool cSC4AutomataControllerManager_0051A530::RemoveController(cISC4Occupant *occupant, const cRZString &name)
{
	ControllerMap_0051A530::iterator found = controllers.find(reinterpret_cast<uint32_t>(occupant));
	if (found != controllers.end())
	{
		for (ControllerList_0051A530::iterator it = found->second.begin(); it != found->second.end(); )
		{
			cSC4AutomataController_0051A530 *controller = *it;
			if (controller->GetTemplateName() == name)
			{
				it = found->second.erase(it);
				cIGZMessageServer2 *server = gMessageServer2_0051A530;
				cIGZMessage2 *message = new cIGZMessage2;
				message->AddRef();
				message->SetType(0xea298d50);
				message->SetVoid1(controller);
				server->MessageSend(message);
				message->Release();
				grid.RemoveController(controller);
				controller->Shutdown();
				controller->Release();
			}
			else
			{
				++it;
			}
		}
		if (found->second.empty())
		{
			controllers.erase(found);
			if (occupant)
				occupant->Release();
			CellMap_0051A530::iterator cell = cells.find(reinterpret_cast<uint32_t>(occupant));
			if (cell != cells.end())
			{
				cell->second.Clear();
				if (occupant)
					occupant->Release();
				cells.erase(cell);
			}
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
