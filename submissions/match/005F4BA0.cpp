typedef unsigned char uint8_t;

#define SLOT(n) virtual void vfn_0x##n();
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)

class cISC4SignpostOccupant
{
public:
	SLOT4(0) SLOT(10) SLOT(14)
	virtual void SetDynamic(bool on);   // +0x18
	virtual void SetEditMode(bool on);   // +0x1c
};
class cISC4PropOccupant { public: SLOT(00) };
class cPropInterface1 { public: SLOT(00) };
class cISC4Occupant
{
public:
	SLOT4(0) SLOT4(1) SLOT4(2) SLOT4(3) SLOT4(4) SLOT4(5) SLOT4(6) SLOT4(7)
	virtual bool IsFlagSet(int flag);                // +0x80
};
class cSC4PropOccupant : public cISC4PropOccupant, public cPropInterface1, public cISC4Occupant
{
public:
	char pad_0x0c[0x68 - 0x0c];
};
class cIS3DModelInstance
{
public:
	SLOT4(0) SLOT4(1) SLOT4(2) SLOT(30)
	virtual short GetProperties();                   // +0x34
	virtual void SetProperties(short properties);    // +0x38
};
class cS3DModelInstanceBasic : public virtual cIS3DModelInstance
{
public:
	cS3DModelInstanceBasic();                        // 0x00801CF0
	virtual void vfn_own();
	virtual short GetProperties();                   // 0x008018E0
	bool HasProperties(const short &mask) { return (cS3DModelInstanceBasic::GetProperties() & mask) != 0; }
	// (__forceinline and the reference parameters are known only from the bytes)
	__forceinline void AddProperties(const short &mask) { SetProperties(GetProperties() | mask); }
	__forceinline void RemoveProperties(const short &mask) { SetProperties(GetProperties() & ~mask); }
private:
	char pad_0x08[0x2c - 0x08];
};
class cS3DRenderer
{
public:
	SLOT4(0) SLOT4(1) SLOT4(2) SLOT4(3) SLOT4(4) SLOT4(5) SLOT4(6) SLOT(70) SLOT(74) SLOT(78)
	virtual void vfn_0x7c(cIS3DModelInstance *model, int reason);
};
extern cS3DRenderer *gRenderer;                      // 0x00B43DD0

struct tColor { uint8_t red, green, blue, alpha; };
enum tSignpostColor { kSignpostColorNormal, kSignpostColorDynamic };
extern const tColor gSignpostColors[2];              // 0x00AA5204, by tSignpostColor
struct tSignpostVertex
{
	float x, y, z;
	uint8_t blue, green, red, alpha;
};

class cSC4SignpostOccupant : public cISC4SignpostOccupant, public cSC4PropOccupant, public cS3DModelInstanceBasic
{
public:
	virtual void SetDynamic(bool on);
private:
	char pad_0x98[0xac - 0x98];
	bool mEditMode;
	char pad_0xad[0x4c8 - 0xad];
	tSignpostVertex vertices[8];                     // +0x4c8
};

#pragma code_seg(".text$005F4BA0")
// Switches model property 1 of the signpost and gives the first four vertices the colour of the new state.
void cSC4SignpostOccupant::SetDynamic(bool on)
{
	if (on == HasProperties(1))
		return;
	cS3DRenderer *renderer = gRenderer;
	bool isShown = IsFlagSet(2);
	if (on)
		AddProperties(1);
	else
		RemoveProperties(1);
	int color = on ? kSignpostColorDynamic : kSignpostColorNormal;
	vertices[0].red = gSignpostColors[color].red;
	vertices[0].green = gSignpostColors[color].green;
	vertices[0].blue = gSignpostColors[color].blue;
	vertices[0].alpha = gSignpostColors[color].alpha;
	vertices[1].red = gSignpostColors[color].red;
	vertices[1].green = gSignpostColors[color].green;
	vertices[1].blue = gSignpostColors[color].blue;
	vertices[1].alpha = gSignpostColors[color].alpha;
	vertices[2].red = gSignpostColors[color].red;
	vertices[2].green = gSignpostColors[color].green;
	vertices[2].blue = gSignpostColors[color].blue;
	vertices[2].alpha = gSignpostColors[color].alpha;
	vertices[3].red = gSignpostColors[color].red;
	vertices[3].green = gSignpostColors[color].green;
	vertices[3].blue = gSignpostColors[color].blue;
	vertices[3].alpha = gSignpostColors[color].alpha;
	if (isShown)
		renderer->vfn_0x7c(this, 5);
	if (mEditMode && !on)
		SetEditMode(false);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
