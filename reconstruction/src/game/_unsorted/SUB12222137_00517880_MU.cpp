// cSC4AutomataControllerManager_00517880::RemoveController
#include <algorithm>
#include <hash_map>
#include <list>
#include "gzcom.h"
#include "cIGZMessageServer2.h"
#include "cISC4AutomataController.h"

class cIGZMessage2 : public cIGZUnknown
{
public:
	cIGZMessage2();                         // 0x009134D6
	static void *operator new(unsigned int size);  // 0x009133DA
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType_00517880() const;
	virtual void SetType(uint32_t type);           // +0x14
	virtual bool OpEq_00517880(const cIGZMessage2 &other) const;
	virtual bool OpLess_00517880(const cIGZMessage2 &other) const;
	virtual bool GetHasData1_00517880() const;
	virtual uint32_t GetData1_00517880() const;
	virtual void *GetVoid1_00517880() const;
	virtual void SetData1_00517880(uint32_t data);
	virtual void SetVoid1(void *data);             // +0x30
	char pad_0x04[0x2c - 4];
};
extern cIGZMessageServer2 *gMessageServer_00517880;   // 0x00B43CCC

class cSC4ControllerGrid_00517880
{
public:
	void RemoveController(cISC4AutomataController *controller);   // 0x005171D0
	char data[0x58 - 0x1c];
};

class cSC4AutomataControllerManager_00517880
{
public:
	virtual bool RemoveController(cISC4AutomataController *controller);
	typedef std::list<cISC4AutomataController *> ControllerList_00517880;
	typedef std::hash_map<unsigned long, ControllerList_00517880> ControllerMap_00517880;
	char pad_0x04[0x1c - 4];
	cSC4ControllerGrid_00517880 grid;      // +0x1C
	ControllerMap_00517880 controllers;    // +0x58
};

#pragma code_seg(".text$00517880")
bool cSC4AutomataControllerManager_00517880::RemoveController(cISC4AutomataController *controller)
{
	bool removed = false;
	if (controller)
	{
		ControllerMap_00517880::iterator group;
		for (group = controllers.begin(); group != controllers.end(); ++group)
		{
			ControllerList_00517880 &members = (*group).second;
			ControllerList_00517880::iterator found = std::find(members.begin(), members.end(), controller);
			if (found != members.end())
			{
				removed = true;
				members.erase(found);

				cIGZMessageServer2 *server = gMessageServer_00517880;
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
		}
	}
	return removed;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
