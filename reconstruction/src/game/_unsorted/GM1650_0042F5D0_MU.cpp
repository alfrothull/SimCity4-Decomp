#include <vector>
#include "cS3DVector3.h"

class cInterfaceA_0042F5D0
{
public:
	virtual void MethodA();
};

class cInterfaceB_0042F5D0
{
public:
	virtual void MethodB();
};

class cInterfaceC_0042F5D0
{
public:
	virtual void MethodC();
};

extern const float gDefaultCoordinate_0042F5D0;   // 0x00B20E10

class cUnknown_0042F5D0
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

struct tAutoPtr_0042F5D0
{
	tAutoPtr_0042F5D0() : object(0) {}
	tAutoPtr_0042F5D0(const tAutoPtr_0042F5D0 &other) : object(other.object)
	{
		if (object)
			object->AddRef();
	}
	~tAutoPtr_0042F5D0()
	{
		if (object)
			object->Release();
	}
	tAutoPtr_0042F5D0 &operator=(const tAutoPtr_0042F5D0 &other);
	void Clear()
	{
		cUnknown_0042F5D0 *old = object;
		if (old)
		{
			object = 0;
			old->Release();
		}
	}
	cUnknown_0042F5D0 *object;
};

class cObject_0042F5D0 : public cInterfaceA_0042F5D0, public cInterfaceB_0042F5D0, public cInterfaceC_0042F5D0
{
public:
	cObject_0042F5D0();
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();

private:
	bool f0c;
	int f10;
	std::vector<tAutoPtr_0042F5D0> items;   // +0x14
	int f20;
	cS3DVector3 position;             // +0x24
	int f30, f34, f38;
};

#pragma code_seg(".text$0042F5D0")
cObject_0042F5D0::cObject_0042F5D0() : f0c(false), f10(0), f20(0), position(gDefaultCoordinate_0042F5D0), f30(0), f34(0), f38(-1) {
	items.resize(6);
	for (int i = 0; i < 6; ++i)
		items[i].Clear();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
