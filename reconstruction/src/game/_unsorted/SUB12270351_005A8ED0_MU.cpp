// Constructor of a class derived from the one at 0x5B2B50 (names inferred, fields named after their offset).
// One component of a vector: a float with its own assignment (inferred; the binary copies it through integer registers
// and keeps the by-value copy of the fill value on the stack, which a plain float never does; same in 005EE360).
struct cVectorComponent_005A8ED0
{
	float value;
	cVectorComponent_005A8ED0() {}
	cVectorComponent_005A8ED0 &operator=(const cVectorComponent_005A8ED0 &other) { value = other.value; return *this; }
};
extern cVectorComponent_005A8ED0 DAT_00b22d40_005A8ED0;                          // fill value of an unset vector component
struct cS3DVector3_005A8ED0
{
	cVectorComponent_005A8ED0 component[3];
	cS3DVector3_005A8ED0() { Fill(DAT_00b22d40_005A8ED0); }
	void Fill(cVectorComponent_005A8ED0 value)
	{
		for (int i = 0; i < 3; ++i)
			component[i] = value;
	}
};

class cBase0_005A8ED0 { public: virtual void vfn_0_005A8ED0(); };
class cBase1_005A8ED0 { public: virtual void vfn_1_005A8ED0(); };
class cParent_005A8ED0 : public cBase0_005A8ED0, public cBase1_005A8ED0
{
public:
	cParent_005A8ED0();                                             // 0x5B2B50
	char pad_0x08[0x220 - 0x08];
};
struct sState_005A8ED0
{
	int field_0x00_005A8ED0, field_0x04_005A8ED0, field_0x08_005A8ED0;
	bool valid;
	sState_005A8ED0() : field_0x00_005A8ED0(0), field_0x04_005A8ED0(0), field_0x08_005A8ED0(0), valid(true) {}
};
struct sValues_005A8ED0
{
	int field_0x00_005A8ED0, field_0x04_005A8ED0, field_0x08_005A8ED0, field_0x0c_005A8ED0, field_0x10_005A8ED0, field_0x14_005A8ED0, field_0x18_005A8ED0, field_0x1c_005A8ED0, field_0x20_005A8ED0, field_0x24_005A8ED0;
	bool field_0x28_005A8ED0;
	sValues_005A8ED0() : field_0x00_005A8ED0(0), field_0x04_005A8ED0(0), field_0x08_005A8ED0(0), field_0x0c_005A8ED0(0), field_0x10_005A8ED0(0), field_0x14_005A8ED0(0), field_0x18_005A8ED0(0),
		field_0x1c_005A8ED0(0), field_0x20_005A8ED0(0), field_0x24_005A8ED0(0), field_0x28_005A8ED0(false) {}
};
class cChild005A8ED0_005A8ED0 : public cParent_005A8ED0
{
public:
	cChild005A8ED0_005A8ED0();
	virtual void vfn_0_005A8ED0();
	virtual void vfn_1_005A8ED0();
private:
	sState_005A8ED0 state;                                          // +0x220
	sValues_005A8ED0 values;                                        // +0x230
	cS3DVector3_005A8ED0 field_0x25c;
	float field_0x268_005A8ED0;
	char pad_0x26c[0x278 - 0x26c];
	int field_0x278_005A8ED0;
};
#pragma code_seg(".text$005A8ED0")
cChild005A8ED0_005A8ED0::cChild005A8ED0_005A8ED0() : field_0x268_005A8ED0(10.0f), field_0x278_005A8ED0(0)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
