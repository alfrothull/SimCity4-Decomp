#include <stddef.h>
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZMessageServer2.h"

// Virtual slots without a known role are named after their vtable offset.
#define SLOT_004555F0(n) virtual void vfn_0x##n();
#define SLOT4_004555F0(n) SLOT_004555F0(n##0) SLOT_004555F0(n##4) SLOT_004555F0(n##8) SLOT_004555F0(n##c)

void *operator new(size_t size);   // 0x005E55E0

class cIGZPersistDBSegment_004555F0 : public cIGZUnknown
{
public:
	SLOT_004555F0(0c)
	virtual bool Init();                              // +0x10
	SLOT_004555F0(14)
	virtual bool Open(bool read, bool write);         // +0x18
	SLOT_004555F0(1c) SLOT_004555F0(20) SLOT_004555F0(24) SLOT_004555F0(28)
	virtual void SetPath(const cRZString &path);      // +0x2c
};

class cSC4DBSegment_004555F0   // TODO(layout): only the size and the slots used here
{
public:
	cSC4DBSegment_004555F0();                                  // 0x005D3740
	SLOT_004555F0(00) SLOT_004555F0(04) SLOT_004555F0(08)
	virtual cIGZPersistDBSegment_004555F0 *AsIGZPersistDBSegment();     // +0x0c
	SLOT_004555F0(10) SLOT_004555F0(14) SLOT_004555F0(18)
	virtual bool LoadClassObjects();                  // +0x1c
	char pad_0x04[0x1d8];
};

class cIGZMessage2 : public cIGZUnknown
{
public:
	void *operator new(size_t size);                  // 0x009133DA
	cIGZMessage2();                            // 0x009134D6
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	SLOT_004555F0(0c) SLOT_004555F0(10)
	virtual void SetType(uint32_t type);              // +0x14
	SLOT_004555F0(18) SLOT_004555F0(1c) SLOT4_004555F0(2)
	virtual void SetVoid1(void *value);               // +0x30
	SLOT_004555F0(34) SLOT_004555F0(38) SLOT_004555F0(3c) SLOT_004555F0(40)
	virtual void SetVoid2(void *value);               // +0x44
	char pad_0x04[0x28];
};

extern cIGZMessageServer2 *gMessageServer_004555F0;    // 0x00B43CCC

class cIGZPersistResourceManager_004555F0
{
public:
	SLOT4_004555F0(0) SLOT4_004555F0(1) SLOT4_004555F0(2) SLOT4_004555F0(3) SLOT4_004555F0(4) SLOT4_004555F0(5) SLOT4_004555F0(6)
	virtual void RegisterDBSegmentBack(cIGZPersistDBSegment_004555F0 *segment);   // +0x70
	SLOT_004555F0(74) SLOT_004555F0(78) SLOT_004555F0(7c) SLOT4_004555F0(8) SLOT4_004555F0(9) SLOT_004555F0(a0) SLOT_004555F0(a4) SLOT_004555F0(a8)
	virtual void ForceGarbageCollection();            // +0xac
};
extern cIGZPersistResourceManager_004555F0 *gResourceManager_004555F0;              // 0x00B43CA8

class cISC4RegionalCity_004555F0
{
public:
	SLOT4_004555F0(0) SLOT4_004555F0(1) SLOT4_004555F0(2) SLOT4_004555F0(3) SLOT4_004555F0(4) SLOT4_004555F0(5) SLOT_004555F0(60) SLOT_004555F0(64) SLOT_004555F0(68)
	virtual uint32_t GetCitySerialNumber();           // +0x6c
};

class cSC4City_004555F0 : public cIGZUnknown
{
public:
	virtual bool Init();                              // +0x0c
	SLOT_004555F0(10) SLOT_004555F0(14)
	virtual void SetCitySerialNumber(uint32_t serialNumber);      // +0x18
	SLOT_004555F0(1c) SLOT_004555F0(20) SLOT_004555F0(24) SLOT_004555F0(28)
	virtual void SetCitySaveFilePath(const cRZString &path);      // +0x2c
	SLOT_004555F0(30) SLOT_004555F0(34) SLOT_004555F0(38)
	virtual void SetCityNameChanged(bool changed);                // +0x3c
};

class cWinSC4App_004555F0
{
public:
	bool DestroyCurrentScreen();                      // 0x004E0E70
	bool CreateCityScreen();                          // 0x004E0DD0
};

class cRZAutoCursor_004555F0   // TODO(layout): 4 bytes, only its constructor and destructor are used
{
public:
	cRZAutoCursor_004555F0(int cursor);                          // 0x00891D9A
	~cRZAutoCursor_004555F0();                                   // 0x00891DCA
	int field_0x00;
};

class cSC4AutoFlushInputMessageQueue_004555F0   // TODO(layout): 0x20 bytes
{
public:
	cSC4AutoFlushInputMessageQueue_004555F0(int interval);     // 0x005F8630
	~cSC4AutoFlushInputMessageQueue_004555F0();                // 0x005F90D0
	int interval;
	char pad_0x04[0x1c];
};

class cSC4AutoLoadStream_004555F0   // TODO(layout)
{
public:
	cSC4AutoLoadStream_004555F0(cIGZPersistDBSegment_004555F0 *segment, uint32_t type, uint32_t group, uint32_t instance);   // 0x005D9E70
	~cSC4AutoLoadStream_004555F0();                            // 0x005D9C30
	bool IsOpen();                                    // 0x005D9670
	char pad_0x00[8];
	void *stream;
	uint16_t version;
};

uint32_t SC4ReadAppLoadSaveVersion_004555F0(cIGZPersistDBSegment_004555F0 *segment);   // 0x005DBF30

class cISC4App_004555F0 : public cIGZUnknown   // vtable 0x00A86AF0
{
public:
	SLOT_004555F0(0c)
	virtual void RunMessageServerPump(uint32_t minMessages, uint32_t maxMessages, uint32_t maxTime);    // +0x10
	virtual void RunMessageServer2Pump(uint32_t minMessages, uint32_t maxMessages, uint32_t maxTime);   // +0x14
	SLOT_004555F0(18) SLOT_004555F0(1c) SLOT4_004555F0(2) SLOT_004555F0(30)
	virtual bool LoadCity(const cRZString &path, cRZAutoRefCount<cISC4RegionalCity_004555F0> *regionalCity);   // +0x34
	virtual bool CloseCity_004555F0();                         // +0x38
};
extern cISC4App_004555F0 *gApp_004555F0;                        // 0x00B43C94
// The six interfaces at the start of cSC4App_004555F0 (vtables set at 0x0044B6A6); only cISC4App_004555F0 at +0x0c is used here.
class cSC4AppBase0_004555F0 { public: SLOT_004555F0(00) };
class cSC4AppBase1_004555F0 { public: SLOT_004555F0(00) };
class cSC4AppBase2_004555F0 { public: SLOT_004555F0(00) };
class cSC4AppBase4_004555F0 { public: SLOT_004555F0(00) };
class cSC4AppBase5_004555F0 { public: SLOT_004555F0(00) };

class cSC4App_004555F0 : public cSC4AppBase0_004555F0, public cSC4AppBase1_004555F0, public cSC4AppBase2_004555F0, public cISC4App_004555F0, public cSC4AppBase4_004555F0, public cSC4AppBase5_004555F0
{
public:
	virtual bool LoadCity(const cRZString &path, cRZAutoRefCount<cISC4RegionalCity_004555F0> *regionalCity);
	virtual bool CloseCity_004555F0();
	bool Read(void *stream, cIGZPersistDBSegment_004555F0 *segment);                                // 0x00454620
	bool PostCityMessage_004555F0(cSC4City_004555F0 *city, uint32_t type, int a, int b, int c);              // 0x00449AF0
	// Inline: 0x0045572C stores the member and calls AddRef (counterpart: 0x00454A10 releases it).
	void SetDBSegment_004555F0(cIGZPersistDBSegment_004555F0 *segment) { dbSegment = segment; dbSegment->AddRef(); }
	void UnregisterCityDBSegment_004555F0();                                                        // 0x00454A10
	char pad_0x18[0x38];
	cWinSC4App_004555F0 *window;                               // +0x50
	int field_0x54;
	cRZAutoRefCount<cISC4RegionalCity_004555F0> *regionalCity; // +0x58
	cSC4City_004555F0 *city;                                   // +0x5c
	char pad_0x60[0x5f4];
	cIGZPersistDBSegment_004555F0 *dbSegment;                  // +0x654
};
#pragma code_seg(".text$004555F0")
bool cSC4App_004555F0::LoadCity(const cRZString &path, cRZAutoRefCount<cISC4RegionalCity_004555F0> *newRegionalCity)
{
	bool loaded = false;
	if (city)
		CloseCity_004555F0();
	regionalCity = newRegionalCity;
	cRZAutoCursor_004555F0 cursor(15);
	cSC4AutoFlushInputMessageQueue_004555F0 autoFlush_004555F0(1000);

	cSC4DBSegment_004555F0 *citySegment = new cSC4DBSegment_004555F0;
	cIGZPersistDBSegment_004555F0 *segment = citySegment->AsIGZPersistDBSegment();
	segment->AddRef();
	segment->Init();
	segment->SetPath(path);
	if (segment->Open(true, false))
	{
		uint32_t fileVersion = SC4ReadAppLoadSaveVersion_004555F0(segment);
		if (fileVersion >= 0x3e && fileVersion <= 0x41)
		{
			cRZString *pathCopy = new cRZString(path);
			pathCopy->AddRef();
			cIGZMessageServer2 *messageServer = gMessageServer_004555F0;
			cRZAutoRefCount<cIGZMessage2> openMessage_004555F0(new cIGZMessage2);
			openMessage_004555F0->SetType(0x26c63340);
			openMessage_004555F0->SetVoid1(segment);
			openMessage_004555F0->SetVoid2(pathCopy);
			messageServer->MessageSend(openMessage_004555F0);
			SetDBSegment_004555F0(segment);
			gResourceManager_004555F0->RegisterDBSegmentBack(segment);
			if (citySegment->LoadClassObjects())
			{
				cSC4AutoLoadStream_004555F0 stream(segment, 0x49dd6f4c, 0x49dd6f4e, 1);
				if (stream.IsOpen() && stream.version == 1 && Read(stream.stream, segment))
				{
					city->SetCitySerialNumber((*regionalCity)->GetCitySerialNumber());
					city->SetCitySaveFilePath(path);
					city->SetCityNameChanged(false);
					window->DestroyCurrentScreen();
					window->CreateCityScreen();
					cRZAutoRefCount<cIGZMessage2> initMessage_004555F0(new cIGZMessage2);
					initMessage_004555F0->SetType(0x26c63341);
					initMessage_004555F0->SetVoid1(segment);
					initMessage_004555F0->SetVoid2(pathCopy);
					messageServer->MessageSend(initMessage_004555F0);
					cRZAutoRefCount<cIGZMessage2> loadedMessage_004555F0(new cIGZMessage2);
					loadedMessage_004555F0->SetType(0x26c63342);
					loadedMessage_004555F0->SetVoid1(segment);
					loadedMessage_004555F0->SetVoid2(pathCopy);
					messageServer->MessageSend(loadedMessage_004555F0);
					PostCityMessage_004555F0(city, 0x26d31ec0, 0, 0, 0);
					city->Init();
					PostCityMessage_004555F0(city, 0x2b96b3ea, 0, 0, 1);
					PostCityMessage_004555F0(city, 0x26d31ec1, 0, 0, 1);
					PostCityMessage_004555F0(city, 0xab96b05f, 0, 0, 1);
					PostCityMessage_004555F0(city, 0xea8ae29a, 0, 0, 1);
					loaded = true;
				}
			}
			pathCopy->Release();
			if (!loaded && city)
			{
				city->Release();
				city = 0;
			}
		}
		if (!loaded)
			UnregisterCityDBSegment_004555F0();
	}
	segment->Release();
	cISC4App_004555F0 *app = gApp_004555F0;
	if (app)
	{
		app->AddRef();
		app->RunMessageServerPump(100, 500, 5000);
		app->RunMessageServer2Pump(100, 500, 5000);
		app->Release();
	}
	if (gResourceManager_004555F0)
		gResourceManager_004555F0->ForceGarbageCollection();
	return loaded;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
