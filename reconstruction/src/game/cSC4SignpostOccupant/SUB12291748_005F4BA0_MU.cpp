#include "cISC4Occupant.h"
#include "cISC4PropOccupant.h"

#define SLOT(n) virtual void vfn_0x##n();
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)

class cISC4SignpostOccupant_005F4BA0
{
public:
	SLOT4(0) SLOT(10) SLOT(14)
	virtual void SetDynamic(bool on);   // +0x18
	virtual void SetEditMode(bool on);   // +0x1c
};
class cPropInterface1_005F4BA0 { public: SLOT(00) };
class cSC4PropOccupant_005F4BA0 : public cISC4PropOccupant, public cPropInterface1_005F4BA0, public cISC4Occupant
{
public:
	char pad_0x0c[0x68 - 0x0c];
};
class cIS3DModelInstance_005F4BA0
{
public:
	SLOT4(0) SLOT4(1) SLOT4(2) SLOT(30)
	virtual short GetProperties();                   // +0x34
	virtual void SetProperties(short properties);    // +0x38
};
class cS3DModelInstanceBasic_005F4BA0 : public virtual cIS3DModelInstance_005F4BA0
{
public:
	cS3DModelInstanceBasic_005F4BA0();                        // 0x00801CF0
	virtual void vfn_own();
	virtual short GetProperties();                   // 0x008018E0
	bool HasProperties(const short &mask) { return (cS3DModelInstanceBasic_005F4BA0::GetProperties() & mask) != 0; }
	// (__forceinline and the reference parameters are known only from the bytes)
	__forceinline void AddProperties(const short &mask) { SetProperties(GetProperties() | mask); }
	__forceinline void RemoveProperties(const short &mask) { SetProperties(GetProperties() & ~mask); }
private:
	char pad_0x08[0x2c - 0x08];
};
class cS3DRenderer_005F4BA0
{
public:
	SLOT4(0) SLOT4(1) SLOT4(2) SLOT4(3) SLOT4(4) SLOT4(5) SLOT4(6) SLOT(70) SLOT(74) SLOT(78)
	virtual void vfn_0x7c(cIS3DModelInstance_005F4BA0 *model, int reason);
};
extern cS3DRenderer_005F4BA0 *gRenderer_005F4BA0;                      // 0x00B43DD0

struct tColor_005F4BA0 { uint8_t red, green, blue, alpha; };
enum tSignpostColor_005F4BA0 { kSignpostColorNormal, kSignpostColorDynamic };
extern const tColor_005F4BA0 gSignpostColors_005F4BA0[2];              // 0x00AA5204, by tSignpostColor
struct tSignpostVertex_005F4BA0
{
	float x, y, z;
	uint8_t blue, green, red, alpha;
};

class cSC4SignpostOccupant_005F4BA0 : public cISC4SignpostOccupant_005F4BA0, public cSC4PropOccupant_005F4BA0, public cS3DModelInstanceBasic_005F4BA0
{
public:
	virtual void SetDynamic(bool on);
private:
	char pad_0x98[0xac - 0x98];
	bool mEditMode;
	char pad_0xad[0x4c8 - 0xad];
	tSignpostVertex_005F4BA0 vertices[8];                     // +0x4c8
};

#pragma code_seg(".text$005F4BA0")
// Switches model property 1 of the signpost and gives the first four vertices the colour of the new state.
void cSC4SignpostOccupant_005F4BA0::SetDynamic(bool on)
{
	if (on == HasProperties(1))
		return;
	cS3DRenderer_005F4BA0 *renderer = gRenderer_005F4BA0;
	bool isShown = IsFlagSet(2);
	if (on)
		AddProperties(1);
	else
		RemoveProperties(1);
	int color = on ? kSignpostColorDynamic : kSignpostColorNormal;
	vertices[0].red = gSignpostColors_005F4BA0[color].red;
	vertices[0].green = gSignpostColors_005F4BA0[color].green;
	vertices[0].blue = gSignpostColors_005F4BA0[color].blue;
	vertices[0].alpha = gSignpostColors_005F4BA0[color].alpha;
	vertices[1].red = gSignpostColors_005F4BA0[color].red;
	vertices[1].green = gSignpostColors_005F4BA0[color].green;
	vertices[1].blue = gSignpostColors_005F4BA0[color].blue;
	vertices[1].alpha = gSignpostColors_005F4BA0[color].alpha;
	vertices[2].red = gSignpostColors_005F4BA0[color].red;
	vertices[2].green = gSignpostColors_005F4BA0[color].green;
	vertices[2].blue = gSignpostColors_005F4BA0[color].blue;
	vertices[2].alpha = gSignpostColors_005F4BA0[color].alpha;
	vertices[3].red = gSignpostColors_005F4BA0[color].red;
	vertices[3].green = gSignpostColors_005F4BA0[color].green;
	vertices[3].blue = gSignpostColors_005F4BA0[color].blue;
	vertices[3].alpha = gSignpostColors_005F4BA0[color].alpha;
	if (isShown)
		renderer->vfn_0x7c(this, 5);
	if (mEditMode && !on)
		SetEditMode(false);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
