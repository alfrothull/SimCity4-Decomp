// cSC4PowerPoleOccupant::GetModelInstances: the power pole puts its own model at its position and
// adds itself, as the only model instance, to the list.

struct cS3DVector3
{
	float x, y, z;

	cS3DVector3() {}
	// codegen-only: the target is written through operator[]; known only from the bytes
	cS3DVector3 &operator=(const cS3DVector3 &other)
	{
		(*this)[0] = other.x;
		(*this)[1] = other.y;
		(*this)[2] = other.z;
		return *this;
	}
	float &operator[](int axis) { return (&x)[axis]; }
};

struct cS3DTransform
{
	unsigned char changeCount;
	unsigned char flags;                    // 1: has a translation
	float rotation[9];
	cS3DVector3 translation;
	float scale;

	void SetTranslation(const cS3DVector3 &position)
	{
		translation = position;
		flags |= 1;
		++changeCount;
	}
};

class cISC4Occupant
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual bool GetPosition(cS3DVector3 *position);                // +0x20
};

class cIS3DModelInstance
{
public:
	virtual void vfn_0x00();
};

class cSC4ModelOccupant
{
public:
	virtual void vfn_0x00();
	virtual void AddRef();                                          // +0x04
	int field_0x04;
	cISC4Occupant occupant;                                         // +0x08
	char pad_0x0c[0x40 - 0x0c];
};

// The virtual base gives the pointer at +0x40 that the original reads to
// turn the occupant into a model instance.
class cSC4PowerPoleOccupant : public cSC4ModelOccupant, public virtual cIS3DModelInstance
{
public:
	void GetModelInstances(int zoom, int rotation, cIS3DModelInstance **models, int capacity, int *count);

	char pad_0x44[0x68 - 0x44];
	cS3DTransform transform;                                        // +0x68
};

#pragma code_seg(".text$00649D00")
void cSC4PowerPoleOccupant::GetModelInstances(int zoom, int rotation, cIS3DModelInstance **models, int capacity, int *count)
{
	cS3DVector3 position;
	occupant.GetPosition(&position);
	*count = 0;
	transform.SetTranslation(position);
	models[(*count)++] = this;
	AddRef();
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
