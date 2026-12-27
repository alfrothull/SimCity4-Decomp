#include <set>
typedef unsigned int uint32_t;
class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t id, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	~cRZAutoRefCount() { if (p) p->Release(); }
	void **AsPPVoid();                               // 0x4F20A0
	operator T *() const { return p; }
	T *operator->() const { return p; }
	T *p;
};
class cIGZString : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0052EB80(); virtual void vfn_0x10_0052EB80();
	virtual const char *ToChar() const;              // +0x14
};
class cIGZMessage2Standard_0052EB80 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0052EB80();
	virtual uint32_t GetType();                      // +0x10
	virtual void SetType(uint32_t type);             // +0x14
	virtual void vfn_0x18_0052EB80(); virtual void vfn_0x1c();
	virtual bool GetHasData1();                         // +0x20, name is a guess
	virtual uint32_t GetData1();                     // +0x24
	virtual uint32_t vfn_0x28();                     // +0x28
	virtual void SetData1(uint32_t value);           // +0x2C
	virtual void vfn_0x30_0052EB80(); virtual void vfn_0x34_0052EB80();
	virtual uint32_t GetData2();                     // +0x38
	virtual cIGZString *GetVoid2();                // +0x3C
	virtual void SetData2(uint32_t value);           // +0x40
	virtual void vfn_0x44_0052EB80(); virtual void vfn_0x48_0052EB80();
	virtual int GetData3();                          // +0x4C
	virtual void vfn_0x50_0052EB80();
	virtual void SetData3(int value);                // +0x54
	virtual void vfn_0x58_0052EB80(); virtual void vfn_0x5c_0052EB80(); virtual void vfn_0x60_0052EB80(); virtual void vfn_0x64_0052EB80(); virtual void vfn_0x68_0052EB80();
	virtual void vfn_0x6c_0052EB80(); virtual void vfn_0x70_0052EB80(); virtual void vfn_0x74_0052EB80(); virtual void vfn_0x78_0052EB80(); virtual void vfn_0x7c_0052EB80();
	virtual cIGZUnknown *GetIGZUnknown();                // +0x80
};
class cRZMessage2Standard_0052EB80 : public cIGZMessage2Standard_0052EB80
{
public:
	cRZMessage2Standard_0052EB80();                           // 0x9134D6
	static void *operator new(size_t size);          // 0x9133DA
	char pad_0x04[0x28];
};
class cRZString                                                  // TODO(layout): 0x14 bytes, opaque here
{
public:
	cRZString();                                     // 0x578390
	~cRZString();                                    // 0x414250
	char pad_0x00[0x14];
};
class cIGZCmdLine_0052EB80 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0052EB80(); virtual void vfn_0x10_0052EB80(); virtual void vfn_0x14_0052EB80(); virtual void vfn_0x18_0052EB80(); virtual void vfn_0x1c();
	virtual void vfn_0x20_0052EB80(); virtual void vfn_0x24_0052EB80(); virtual void vfn_0x28(); virtual void vfn_0x2c_0052EB80(); virtual void vfn_0x30_0052EB80();
	virtual void vfn_0x34_0052EB80(); virtual void vfn_0x38_0052EB80(); virtual void vfn_0x3c();
	virtual const cIGZString &operator[](int index) const;   // +0x40
};
class cRZCmdLine_0052EB80 : public cIGZCmdLine_0052EB80                            // TODO(layout): 0x3C bytes, opaque here
{
public:
	cRZCmdLine_0052EB80(const char *text);                    // 0x914E14
	virtual bool QueryInterface(uint32_t id, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	~cRZCmdLine_0052EB80();                                   // 0x419490
	int GetCount() const;                            // 0x913E8A
	char pad_0x04[0x38];
};
class cISC4CitySituationAdvice_0052EB80 : public cIGZUnknown {};
class cISC4SituationProvider_0052EB80 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0052EB80(); virtual void vfn_0x10_0052EB80(); virtual void vfn_0x14_0052EB80(); virtual void vfn_0x18_0052EB80(); virtual void vfn_0x1c();
	virtual void vfn_0x20_0052EB80(); virtual void vfn_0x24_0052EB80();
	virtual std::set<cIGZUnknown *> &GetObjects();   // +0x28
};
class cISC4AdvisorSystem_0052EB80                                         // 0xB43D34
{
public:
	virtual void vfn_0x00_0052EB80(); virtual void vfn_0x04_0052EB80(); virtual void vfn_0x08_0052EB80(); virtual void vfn_0x0c_0052EB80(); virtual void vfn_0x10_0052EB80();
	virtual void vfn_0x14_0052EB80(); virtual void vfn_0x18_0052EB80();
	virtual cISC4SituationProvider_0052EB80 *vfn_0x1c(int);   // +0x1C
};
class cIGZMessageServer2_0052EB80                                         // 0xB43CCC
{
public:
	virtual void vfn_0x00_0052EB80(); virtual void vfn_0x04_0052EB80(); virtual void vfn_0x08_0052EB80(); virtual void vfn_0x0c_0052EB80();
	virtual bool MessagePost(cIGZMessage2Standard_0052EB80 *message, int);   // +0x10
};
class cISC4View3DWin_0052EB80
{
public:
	virtual void vfn_0x00_0052EB80(); virtual void vfn_0x04_0052EB80(); virtual void vfn_0x08_0052EB80(); virtual void vfn_0x0c_0052EB80(); virtual void vfn_0x10_0052EB80();
	virtual void vfn_0x14_0052EB80(); virtual void vfn_0x18_0052EB80(); virtual void vfn_0x1c(); virtual void vfn_0x20_0052EB80(); virtual void vfn_0x24_0052EB80();
	virtual void vfn_0x28(); virtual void vfn_0x2c_0052EB80(); virtual void vfn_0x30_0052EB80(); virtual void vfn_0x34_0052EB80(); virtual void vfn_0x38_0052EB80();
	virtual void vfn_0x3c(); virtual void vfn_0x40_0052EB80(); virtual void vfn_0x44_0052EB80(); virtual void vfn_0x48_0052EB80(); virtual void vfn_0x4c_0052EB80();
	virtual void vfn_0x50_0052EB80(); virtual void vfn_0x54_0052EB80(); virtual void vfn_0x58_0052EB80(); virtual void vfn_0x5c_0052EB80(); virtual void vfn_0x60_0052EB80();
	virtual void vfn_0x64_0052EB80(); virtual void vfn_0x68_0052EB80(); virtual void vfn_0x6c_0052EB80(); virtual void vfn_0x70_0052EB80(); virtual void vfn_0x74_0052EB80();
	virtual void vfn_0x78_0052EB80(); virtual void vfn_0x7c_0052EB80(); virtual void vfn_0x80_0052EB80(); virtual void vfn_0x84_0052EB80(); virtual void vfn_0x88_0052EB80();
	virtual void vfn_0x8c_0052EB80(); virtual void vfn_0x90_0052EB80(); virtual void vfn_0x94_0052EB80(); virtual void vfn_0x98_0052EB80(); virtual void vfn_0x9c_0052EB80();
	virtual void vfn_0xa0_0052EB80(); virtual void vfn_0xa4_0052EB80(); virtual void vfn_0xa8_0052EB80(); virtual void vfn_0xac_0052EB80(); virtual void vfn_0xb0_0052EB80();
	virtual void vfn_0xb4_0052EB80(); virtual void vfn_0xb8_0052EB80(); virtual void vfn_0xbc_0052EB80(); virtual void vfn_0xc0_0052EB80(); virtual void vfn_0xc4_0052EB80();
	virtual void vfn_0xc8_0052EB80(); virtual void vfn_0xcc_0052EB80(); virtual void vfn_0xd0_0052EB80(); virtual void vfn_0xd4_0052EB80(); virtual void vfn_0xd8_0052EB80();
	virtual void vfn_0xdc_0052EB80(); virtual void vfn_0xe0_0052EB80();
	virtual void vfn_0xe4();                         // +0xE4
};
extern cIGZMessageServer2_0052EB80 *gMessageServer_0052EB80;                       // 0xB43CCC
extern cISC4AdvisorSystem_0052EB80 *gAdvisorSystem_0052EB80;                       // 0xB43D34
extern cISC4View3DWin_0052EB80 *gGlobal0xB43DC4_0052EB80;                     // 0xB43DC4
unsigned long __cdecl RZStrToUL_0052EB80(const char *text, char **end, int base);   // 0x9F038B
class cISC4View_0052EB80 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0052EB80(); virtual void vfn_0x10_0052EB80();
	virtual void vfn_0x14_0052EB80(); virtual void vfn_0x18_0052EB80(); virtual void vfn_0x1c(); virtual void vfn_0x20_0052EB80(); virtual void vfn_0x24_0052EB80();
	virtual void vfn_0x28(); virtual void vfn_0x2c_0052EB80(); virtual void vfn_0x30_0052EB80(); virtual void vfn_0x34_0052EB80(); virtual void vfn_0x38_0052EB80();
	virtual bool vfn_0x3c(int);                      // +0x3C
};
class cSC4MessageObjectRef_0052EB80                                       // 0x5447B0: ref-counted assignment
{
public:
	cSC4MessageObjectRef_0052EB80 &operator=(cIGZUnknown *object);
	cIGZUnknown *p;
};
class cISC4CitySituationManager_0052EB80
{
public:
	virtual void vfn_0x00_0052EB80(); virtual void vfn_0x04_0052EB80(); virtual void vfn_0x08_0052EB80(); virtual void vfn_0x0c_0052EB80(); virtual void vfn_0x10_0052EB80();
	virtual void vfn_0x14_0052EB80(); virtual void vfn_0x18_0052EB80(); virtual void vfn_0x1c(); virtual void vfn_0x20_0052EB80(); virtual void vfn_0x24_0052EB80();
	virtual void vfn_0x28(); virtual void vfn_0x2c_0052EB80(); virtual void vfn_0x30_0052EB80(); virtual void vfn_0x34_0052EB80(); virtual void vfn_0x38_0052EB80();
	virtual void vfn_0x3c(); virtual void vfn_0x40_0052EB80(); virtual void vfn_0x44_0052EB80(); virtual void vfn_0x48_0052EB80(); virtual void vfn_0x4c_0052EB80();
	virtual void vfn_0x50_0052EB80();
	virtual void vfn_0x54_0052EB80(uint32_t id, bool, int);   // +0x54
	virtual void vfn_0x58_0052EB80(); virtual void vfn_0x5c_0052EB80(); virtual void vfn_0x60_0052EB80(); virtual void vfn_0x64_0052EB80(); virtual void vfn_0x68_0052EB80();
	virtual void vfn_0x6c_0052EB80(); virtual void vfn_0x70_0052EB80(); virtual void vfn_0x74_0052EB80(); virtual void vfn_0x78_0052EB80(); virtual void vfn_0x7c_0052EB80();
	virtual void vfn_0x80_0052EB80(); virtual void vfn_0x84_0052EB80(); virtual void vfn_0x88_0052EB80(); virtual void vfn_0x8c_0052EB80(); virtual void vfn_0x90_0052EB80();
	virtual void vfn_0x94_0052EB80(); virtual void vfn_0x98_0052EB80();
	virtual void vfn_0x9c_0052EB80();                         // +0x9C
};
class cIGZMessageTarget2_0052EB80 : public cIGZUnknown
{
public:
	virtual bool DoMessage(cIGZMessage2Standard_0052EB80 *message);
};
class cSC4CitySituationManager_0052EB80 : public cISC4CitySituationManager_0052EB80, public cIGZMessageTarget2_0052EB80
{
public:
	virtual bool DoMessage(cIGZMessage2Standard_0052EB80 *message);
	bool vfn_00524580_0052EB80();
	void vfn_0052E710_0052EB80(uint32_t);
	void vfn_0052C020_0052EB80(uint32_t);
	void vfn_00524CC0_0052EB80();
	void vfn_0052A380_0052EB80(cISC4CitySituationAdvice_0052EB80 *situation);
	bool vfn_0052E300_0052EB80(int);
	void vfn_00524DF0_0052EB80(cISC4CitySituationAdvice_0052EB80 *situation);
	void vfn_00525330_0052EB80(int);
	void vfn_0052E910_0052EB80(cISC4CitySituationAdvice_0052EB80 *situation, uint32_t);
	void vfn_0052A7D0_0052EB80(uint32_t);
	void HandleSituationUntriggered_0052EB80(cISC4CitySituationAdvice_0052EB80 *situation);   // 0x52A650
	void vfn_0052E670_0052EB80(uint32_t);
	char pad_0x008[0x9f1 - 8];
	bool field_0x9f1;
	char pad_0x9f2[2];
	cRZAutoRefCount<cISC4View_0052EB80> field_0x9f4;
	char pad_0x9f8[0xa28 - 0x9f8];
	int field_0xa28;
	char pad_0xa2c[0xa4c - 0xa2c];
	uint32_t field_0xa4c;
	char pad_0xa50[0xa9c - 0xa50];
	cSC4MessageObjectRef_0052EB80 field_0xa9c;
};
#pragma code_seg(".text$0052EB80")
bool cSC4CitySituationManager_0052EB80::DoMessage(cIGZMessage2Standard_0052EB80 *message)
{
	switch (message->GetType())
	{
	case 0x230e27ac:
		if (message->GetData1() == 0x8c4136db)
		{
			cRZCmdLine_0052EB80 arguments(message->GetVoid2()->ToChar());
			cRZString unused;
			if (arguments.GetCount() >= 2)
			{
				unsigned long id = RZStrToUL_0052EB80(arguments[1].ToChar(), 0, 16);
				if (id)
				{
					cIGZMessage2Standard_0052EB80 *trigger = new cRZMessage2Standard_0052EB80;
					trigger->AddRef();
					trigger->SetType(0xac1045ef);
					trigger->SetData1(id);
					trigger->SetData2(1);
					trigger->SetData3(0);
					gMessageServer_0052EB80->MessagePost(trigger, 0);
					trigger->Release();
				}
			}
		}
		break;
	case 0x0bb324bd:
		if (field_0x9f4 && !vfn_00524580_0052EB80())
			vfn_0x9c_0052EB80();
		break;
	case 0x09d92fc3:
	{
		uint32_t id = message->vfn_0x28();
		switch (message->GetData2())
		{
		case 9:
			vfn_0052E710_0052EB80(id);
			break;
		case 12:
			if (message->GetData3() != 20)
				break;
		case 11:
			vfn_0052C020_0052EB80(id);
			break;
		case 2:
			if (id == field_0xa4c)
				vfn_00524CC0_0052EB80();
			break;
		}
		break;
	}
	case 0x26d31ec1:
		if (field_0x9f1 && gAdvisorSystem_0052EB80)
		{
			cISC4SituationProvider_0052EB80 *provider = gAdvisorSystem_0052EB80->vfn_0x1c(29);
			if (provider)
			{
				std::set<cIGZUnknown *> &objects = provider->GetObjects();
				std::set<cIGZUnknown *>::iterator it = objects.begin(), end = objects.end();
				for (; it != end; ++it)
				{
					cIGZUnknown *object = *it;
					cRZAutoRefCount<cISC4CitySituationAdvice_0052EB80> situation;
					if (object && object->QueryInterface(0x6beb1e8a, situation.AsPPVoid()))
						vfn_0052A380_0052EB80(situation);
				}
			}
		}
		break;
	case 0x86ad10ee:
		vfn_0052E300_0052EB80(message->GetData3());
		break;
	case 0x6bb350e4:
	{
		cIGZUnknown *object = message->GetIGZUnknown();
		cRZAutoRefCount<cISC4CitySituationAdvice_0052EB80> situation;
		if (object && object->QueryInterface(0x6beb1e8a, situation.AsPPVoid()))
			vfn_00524DF0_0052EB80(situation);
		break;
	}
	case 0x2c16bde7:
		gGlobal0xB43DC4_0052EB80->vfn_0xe4();
		if (field_0xa28)
			vfn_00525330_0052EB80(field_0xa28);
		vfn_0052E910_0052EB80(0, 0);
		break;
	case 0x8a09fa64:
	{
		cIGZUnknown *object = message->GetIGZUnknown();
		cRZAutoRefCount<cISC4CitySituationAdvice_0052EB80> situation;
		if (object && object->QueryInterface(0x6beb1e8a, reinterpret_cast<void **>(&situation.p)))
			vfn_0052A380_0052EB80(situation);
		break;
	}
	case 0x99ef1142:
		vfn_0052A7D0_0052EB80(message->vfn_0x28());
		break;
	case 0x8a09fa65:
	{
		cIGZUnknown *object = message->GetIGZUnknown();
		cRZAutoRefCount<cISC4CitySituationAdvice_0052EB80> situation;
		if (object && object->QueryInterface(0x6beb1e8a, situation.AsPPVoid()))
			HandleSituationUntriggered_0052EB80(situation);
		break;
	}
	case 0x8a09fa67:
		break;
	case 0x99ef1143:
		vfn_0052E670_0052EB80(message->vfn_0x28());
		break;
	case 0xebb67ef7:
	{
		cIGZUnknown *object = message->GetIGZUnknown();
		cRZAutoRefCount<cISC4CitySituationAdvice_0052EB80> situation;
		if (object)
			object->QueryInterface(0x6beb1e8a, situation.AsPPVoid());
		uint32_t id = 0;
		if (message->GetHasData1())
			id = message->vfn_0x28();
		gGlobal0xB43DC4_0052EB80->vfn_0xe4();
		if (field_0xa28)
			vfn_00525330_0052EB80(field_0xa28);
		vfn_0052E910_0052EB80(situation, id);
		break;
	}
	case 0xcc0d905f:
		if (field_0x9f4 && field_0x9f4->vfn_0x3c(8))
		{
			cIGZUnknown *object = message->GetIGZUnknown();
			if (object)
				field_0xa9c = object;
		}
		break;
	case 0xac1045ef:
	{
		uint32_t id = message->GetData1();
		bool enable = message->GetData2() != 0;
		int value = message->GetData3();
		vfn_0x54_0052EB80(id, enable, value);
		break;
	}
	default:
		return false;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
