// cSC4PropOccupantTerrainDecal_005EE360 constructor (class name from the neighbours in this area; members named after their offset).

// One component of a vector: a float with its own assignment (inferred; the binary copies it through integer registers
// and keeps the by-value copy of the fill value on the stack, which a plain float never does; same in 005A8ED0).
struct cVectorComponent_005EE360
{
	float value;
	cVectorComponent_005EE360() {}
	cVectorComponent_005EE360 &operator=(const cVectorComponent_005EE360 &other) { value = other.value; return *this; }
};
extern cVectorComponent_005EE360 DAT_00b231a0_005EE360;                          // fill value of an unset vector component
struct cS3DVector2_005EE360
{
	cVectorComponent_005EE360 component[2];
	cS3DVector2_005EE360() { Fill(DAT_00b231a0_005EE360); }
	void Fill(cVectorComponent_005EE360 value)
	{
		for (int i = 0; i < 2; ++i)
			component[i] = value;
	}
};
// four words that the binary clears together after the vtables are set (type unknown)
struct sFourWords_005EE360
{
	int field_0x00_005EE360, field_0x04_005EE360, field_0x08_005EE360, field_0x0c_005EE360;
	sFourWords_005EE360() : field_0x00_005EE360(0), field_0x04_005EE360(0), field_0x08_005EE360(0), field_0x0c_005EE360(0) {}
};
template <class T> struct tAutoPointer_005EE360 { T *pointer; tAutoPointer_005EE360() : pointer(0) {} };

class cBase0_005EE360 { public: virtual void vfn_0_005EE360(); };
class cBase1_005EE360 { public: virtual void vfn_1_005EE360(); };
class cBase2_005EE360 { public: virtual void vfn_2_005EE360(); };
class cBase3_005EE360 { public: virtual void vfn_3_005EE360(); };
class cBase4_005EE360 { public: virtual void vfn_4_005EE360(); int field_0x04_005EE360[4]; };
class cBase5_005EE360 { public: virtual void vfn_5_005EE360(); };
class cSC4PropOccupant_005EE360 : public cBase0_005EE360, public cBase1_005EE360, public cBase2_005EE360, public cBase3_005EE360, public cBase4_005EE360, public cBase5_005EE360
{
public:
	cSC4PropOccupant_005EE360();                                    // 0x5EE050
	char pad_0x28[0x68 - 0x28];
};
class cITerrainDecal_005EE360 { public: virtual void vfn_i_005EE360(); };

class cSC4PropOccupantTerrainDecal_005EE360 : public cITerrainDecal_005EE360, public cSC4PropOccupant_005EE360
{
public:
	cSC4PropOccupantTerrainDecal_005EE360();
	virtual void vfn_i_005EE360();
	virtual void vfn_0_005EE360();
	virtual void vfn_1_005EE360();
	virtual void vfn_2_005EE360();
	virtual void vfn_3_005EE360();
	virtual void vfn_4_005EE360();
	virtual void vfn_5_005EE360();
private:
	int field_0x6c_005EE360;
	sFourWords_005EE360 field_0x70;
	cS3DVector2_005EE360 field_0x80;
	float field_0x88_005EE360, field_0x8c_005EE360;
	int field_0x90_005EE360;
	float field_0x94_005EE360;
	bool field_0x98_005EE360, field_0x99_005EE360, field_0x9a_005EE360;
	tAutoPointer_005EE360<int> field_0x9c;
};
#pragma code_seg(".text$005EE360")
cSC4PropOccupantTerrainDecal_005EE360::cSC4PropOccupantTerrainDecal_005EE360()
	: field_0x6c_005EE360(-1), field_0x88_005EE360(1.0f), field_0x8c_005EE360(1.0f), field_0x90_005EE360(0), field_0x94_005EE360(1.0f),
	field_0x98_005EE360(false), field_0x99_005EE360(false), field_0x9a_005EE360(false)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
