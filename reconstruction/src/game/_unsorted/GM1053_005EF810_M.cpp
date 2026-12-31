#include <vector>
#include "cS3DVector3.h"

class cInterfaceA_005EF810
{
public:
	virtual void MethodA();
};

class cInterfaceB_005EF810
{
public:
	virtual void MethodB();
};

class cInterfaceC_005EF810
{
public:
	virtual void MethodC();
};

class cInterfaceD_005EF810
{
public:
	virtual void MethodD();
};

class cInterfaceE_005EF810
{
public:
	virtual void MethodE();

private:
	int unknown[4];
};

class cInterfaceF_005EF810
{
public:
	virtual void MethodF();

private:
	int unknown[16];
};

class cObjectBase_005EF810 : public cInterfaceA_005EF810, public cInterfaceB_005EF810, public cInterfaceC_005EF810, public cInterfaceD_005EF810,
	public cInterfaceE_005EF810, public cInterfaceF_005EF810
{
public:
	cObjectBase_005EF810();   // 0x005EE050
};

class cInterfaceH_005EF810
{
public:
	virtual void MethodH();
};

class cModelBase_005EF810 : public virtual cInterfaceH_005EF810
{
public:
	cModelBase_005EF810();   // 0x00801CF0
	virtual void MethodG();

private:
	int unknown[9];
};

extern const float gDefaultCoordinate_005EF810;   // 0x00B231A0

struct tTransform_005EF810
{
	tTransform_005EF810() : scale(gDefaultCoordinate_005EF810), offset(gDefaultCoordinate_005EF810) {
		scale.Set(1.0f, 1.0f, 1.0f);
		offset.Set(0.0f, 0.0f, 0.0f);
	}
	cS3DVector3 scale, offset;
};

class cObject_005EF810 : public cObjectBase_005EF810, public cModelBase_005EF810
{
public:
	cObject_005EF810();
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();
	virtual void MethodD();
	virtual void MethodE();
	virtual void MethodF();
	virtual void MethodG();
	virtual void MethodH();

private:
	std::vector<int> items;       // +0x94
	tTransform_005EF810 transform;       // +0xa0
	cS3DVector3 rotation;          // +0xb8
	cS3DVector3 position;          // +0xc4
};

#pragma code_seg(".text$005EF810")
cObject_005EF810::cObject_005EF810() : rotation(0.0f, 0.0f, 0.0f), position(gDefaultCoordinate_005EF810) {
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
