//@@block 005140A0
// cSC4Automaton_005140A0 constructor. The member classes follow from the destructor 0x00513E60: smart pointers at +0x98, +0xb0 and
// +0xcc, vectors at +0xb4, +0xc0, +0x110 and +0x1c8, a list at +0x188. Member names are inferred.
#include <list>
#include <vector>
#include "cRZAutoRefCount.h"
#include "cGZPersistResourceKey.h"
#include "cS3DVector3.h"

extern float DAT_00b21ba4_005140A0;                              // fill value of an unset vector component
extern const cS3DVector3 DAT_00b09a04_005140A0;                  // (-1, -2, -3)
// Default speed. Only this constructor reads it (0x514142, 0x5142a3). File-static: the load at 0x514142 stands before the
// store to +0x7c, which cl does only when no pointer can reach the variable; with extern 13 instructions differ.
static float DAT_00b09970 = 0.027777778f;
struct cIGZUnknown_005140A0_005140A0
{
	virtual bool QueryInterface(unsigned int iid, void **object);
	virtual unsigned int AddRef();
	virtual unsigned int Release();
};
struct cIS3DModelInstanceAnimated_005140A0 : virtual cIGZUnknown_005140A0_005140A0
{
	virtual void vfn_0x00_005140A0();
};
// A value that moves from start to target over the duration.
struct cTimedValue_005140A0
{
	float start, target, duration, elapsed;
	cTimedValue_005140A0(float value) { duration = elapsed = 0.0f; start = target = value; }
};
struct cScaleAndOffset_005140A0
{
	cS3DVector3 scale, offset;
	cScaleAndOffset_005140A0() : scale(DAT_00b21ba4_005140A0), offset(DAT_00b21ba4_005140A0) { scale = cS3DVector3(1.0f, 1.0f, 1.0f); offset = cS3DVector3(0.0f, 0.0f, 0.0f); }
};
struct cModelState_005140A0 { int field[15]; char field_0x3c_005140A0; cModelState_005140A0(); };        // 0x00803060
struct cModelSelector_005140A0 { virtual void vfn_0x00_005140A0(); int field_0x04, field_0x08[3]; cModelSelector_005140A0(); };   // 0x005E8670

// Base classes, with one virtual function each: the constructor only stores their vtables.
struct cISC4Automaton_005140A0 { virtual void vfn_automaton_005140A0(); };
struct cISC4Occupant_005140A0 { virtual void vfn_occupant_005140A0(); };
struct cIGZSerializable_005140A0 { virtual void vfn_serializable_005140A0(); };
struct cSCPropertyHolder_005140A0
{
	virtual void vfn_properties_005140A0();
	int field_0x04[4];
};
struct cSCPropertyHolderPart_005140A0 { virtual void vfn_part_005140A0(); };                    // vtable at +0x14 of the property holder
struct cPropertyHolderBases_005140A0 : cSCPropertyHolder_005140A0, cSCPropertyHolderPart_005140A0
{
	int field_0x18;
};
struct cSC4Occupant_005140A0 : cISC4Occupant_005140A0, cIGZSerializable_005140A0, cPropertyHolderBases_005140A0
{
	unsigned int occupantType;       // +0x24
	unsigned char field_0x28;
	char pad_0x29[3];
	short field_0x2c;
	char field_0x2e;
	unsigned char occupantFlags;     // +0x2f
	int field_0x30;
	cSC4Occupant_005140A0();                                                           // 0x005E9220
};
struct cIGZMessage2_005140A0;
struct cIGZMessageTarget2_005140A0 : cIGZUnknown_005140A0_005140A0 { virtual bool DoMessage(cIGZMessage2_005140A0 *message); };   // vtable 0xA81174

struct cSC4Automaton_005140A0 : cISC4Automaton_005140A0, cSC4Occupant_005140A0, cIGZMessageTarget2_005140A0
{
	bool field_0x3c_005140A0;
	cS3DVector3 position;            // +0x40
	cS3DVector3 destination;         // +0x4c
	cS3DVector3 direction_005140A0;           // +0x58
	cS3DVector3 field_0x64_005140A0;
	cS3DVector3 field_0x70_005140A0;
	float length;                    // +0x7c
	float maximumSpeed_005140A0;              // +0x80
	unsigned int flags;              // +0x84
	int field_0x88_005140A0, field_0x8c_005140A0;
	bool field_0x90_005140A0;
	int field_0x94_005140A0;
	cRZAutoRefCount<cIGZUnknown_005140A0_005140A0> field_0x98;
	int field_0x9c_005140A0, field_0xa0_005140A0;
	cS3DVector3 field_0xa4;
	cRZAutoRefCount<cIGZUnknown_005140A0_005140A0> field_0xb0;
	std::vector<void *> states;      // +0xb4
	std::vector<cGZPersistResourceKey> modelKeys;   // +0xc0
	cRZAutoRefCount<cIS3DModelInstanceAnimated_005140A0> animatedModel;   // +0xcc
	cModelState_005140A0 model;               // +0xd0
	std::vector<void *> models;      // +0x110
	cGZPersistResourceKey modelKey;  // +0x11c
	unsigned int modelInstance_005140A0;      // +0x128
	cModelState_005140A0 activeModel;         // +0x12c
	int field_0x16c;
	cScaleAndOffset_005140A0 field_0x170;
	std::list<int> field_0x188;
	cModelSelector_005140A0 selector;         // +0x18c
	cTimedValue_005140A0 currentSpeed_005140A0;        // +0x1a0
	cTimedValue_005140A0 field_0x1b0_005140A0;
	float collideTime_005140A0;               // +0x1c0
	int field_0x1c4_005140A0;
	std::vector<void *> field_0x1c8;
	int field_0x1d4_005140A0, field_0x1d8_005140A0;
	bool field_0x1dc_005140A0;
	int field_0x1e0_005140A0;
	cSC4Automaton_005140A0(int unused, cGZPersistResourceKey key);
	bool AddModelResourceKey_005140A0(const cGZPersistResourceKey &key);   // 0x00510360
	virtual void vfn_automaton_005140A0();
	virtual void vfn_occupant_005140A0();
	virtual void vfn_serializable_005140A0();
	virtual void vfn_properties_005140A0();
	virtual void vfn_part_005140A0();
	virtual bool DoMessage(cIGZMessage2_005140A0 *message);
};

#pragma code_seg(".text$005140A0")
cSC4Automaton_005140A0::cSC4Automaton_005140A0(int, cGZPersistResourceKey key) : field_0x3c_005140A0(false), position(DAT_00b09a04_005140A0), destination(DAT_00b09a04_005140A0), direction_005140A0(1.0f, 0.0f, 0.0f), field_0x64_005140A0(-10000.0f, -10000.0f, -10000.0f), field_0x70_005140A0(-10000.0f, -10000.0f, -10000.0f), length(0.0f), maximumSpeed_005140A0(DAT_00b09970), flags(0), field_0x88_005140A0(0), field_0x8c_005140A0(0), field_0x90_005140A0(false), field_0x94_005140A0(0), field_0x9c_005140A0(0), field_0xa0_005140A0(0), field_0xa4(DAT_00b21ba4_005140A0), modelInstance_005140A0(0), currentSpeed_005140A0(DAT_00b09970), field_0x1b0_005140A0(1.0f), collideTime_005140A0(0.0f), field_0x1c4_005140A0(0), field_0x1d4_005140A0(0), field_0x1d8_005140A0(0), field_0x1dc_005140A0(false), field_0x1e0_005140A0(0) {
	occupantType = 0x49d57875;
	occupantFlags |= 0x10;
	if (key.instance)
		AddModelResourceKey_005140A0(key);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
