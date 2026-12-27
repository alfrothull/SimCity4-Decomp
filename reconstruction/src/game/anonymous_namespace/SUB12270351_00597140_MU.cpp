// cParticleSourceCommand_00597140::Parse (vtable 0x00A9FB18, slot 3): the "source" line of a particle effect.
// Reads the emitter shape and its placement switches into the effect description.
#include <vector>
#include "cRZString.h"

typedef std::vector<cRZString> ArgumentList_00597140;
typedef std::vector<unsigned long> IndexList_00597140;

// bit pattern of an unset vector component; the binary copies it as an integer and stores it before each float load
extern int DAT_00b22cc0_00597140;

inline float UnsetValue_00597140()
{
	union { int bits; float value; } unset;
	unset.bits = DAT_00b22cc0_00597140;
	return unset.value;
}

struct cS3DVector2_00597140
{
	float x, y;

	cS3DVector2_00597140(float ax, float ay) : x(ax), y(ay) {}
	cS3DVector2_00597140(const cS3DVector2_00597140 &o) : x(o.x), y(o.y) {}
};

struct cS3DVector3_00597140
{
	float x, y, z;

	explicit cS3DVector3_00597140(float value) : x(value), y(value), z(value) {}
	cS3DVector3_00597140(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_00597140(const cS3DVector3_00597140 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_00597140 &operator=(const cS3DVector3_00597140 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_00597140 &operator+=(const cS3DVector3_00597140 &o) { x += o.x; y += o.y; z += o.z; return *this; }
	cS3DVector3_00597140 operator-() const { return cS3DVector3_00597140(-x, -y, -z); }
};

struct cS3DBox3_00597140
{
	cS3DVector3_00597140 min, max;

	cS3DBox3_00597140(const cS3DVector3_00597140 &low, const cS3DVector3_00597140 &high) : min(low), max(high) {}
	// codegen-only: __forceinline, plain form tested here: cl expands only some of the uses (0.459), the original all of them
	__forceinline cS3DBox3_00597140 &operator+=(const cS3DVector3_00597140 &offset) { min += offset; max += offset; return *this; }
};

extern IndexList_00597140 gArgumentIndices_00597140;                                                          // 0xB22D2C
// finds a switch and the places of the arguments that follow it
bool FindSwitchArguments_00597140(IndexList_00597140 *indices, const ArgumentList_00597140 *arguments, const char *name, unsigned minCount); // 0x67A7D0
float ParseFloat_00597140(const cRZString &text);                                                    // 0x67BBA0
cS3DVector2_00597140 ParseVector2_00597140(const cRZString &text);                                            // 0x67BF90
cS3DVector3_00597140 ParseVector3_00597140(const cRZString &text);                                            // 0x67C060
cS3DVector2_00597140 ParseHeightRange_00597140(const ArgumentList_00597140 *arguments, const IndexList_00597140 *indices);      // 0x5965B0

// every flag update is stored on its own in the binary, also two in a row: cl merges updates of a plain unsigned int
struct tEffectFlags_00597140
{
	unsigned int bits;

	tEffectFlags_00597140 &operator|=(unsigned int mask) { bits |= mask; return *this; }
};

struct cSC4ParticlesDescription_00597140
{
	unsigned char pad_0x000[0xf0];
	tEffectFlags_00597140 flags;                                         // +0x0f0
	unsigned int field_0xf4;
	tEffectFlags_00597140 moreFlags;                                     // +0x0f8
	unsigned char pad_0x0fc[0x140 - 0xfc];
	cS3DBox3_00597140 sourceBox;                                         // +0x140
	unsigned char pad_0x158[0x248 - 0x158];
	float minHeight;                                            // +0x248
	float maxHeight;                                            // +0x24c
	unsigned char pad_0x250[0x2c8 - 0x250];
	float diceSize;                                             // +0x2c8
};

class cParticleSourceCommand_00597140
{
public:
	virtual void vfn_0x00_00597140();
	virtual void vfn_0x04_00597140();
	virtual void vfn_0x08_00597140();
	virtual void Parse(const ArgumentList_00597140 *arguments, cSC4ParticlesDescription_00597140 *description);
};

#pragma code_seg(".text$00597140")
void cParticleSourceCommand_00597140::Parse(const ArgumentList_00597140 *arguments, cSC4ParticlesDescription_00597140 *description)
{
	cS3DBox3_00597140 box_00597140(cS3DVector3_00597140(-1.0f, 0.0f, -1.0f), cS3DVector3_00597140(1.0f, 0.0f, 1.0f));

	if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "point", 0))
	{
		box_00597140.min = cS3DVector3_00597140(0.0f, 0.0f, 0.0f);
		box_00597140.max = cS3DVector3_00597140(0.0f, 0.0f, 0.0f);
		if (gArgumentIndices_00597140.size() > 0)
			box_00597140 += ParseVector3_00597140((*arguments)[gArgumentIndices_00597140[0]]);
	}
	else if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "square", 1))
	{
		float extent = ParseFloat_00597140((*arguments)[gArgumentIndices_00597140[0]]);
		cS3DVector3_00597140 size(extent, 0.0f, extent);
		box_00597140.min = -size;
		box_00597140.max = size;
		if (gArgumentIndices_00597140.size() > 1)
			box_00597140 += ParseVector3_00597140((*arguments)[gArgumentIndices_00597140[1]]);
	}
	else if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "quad", 1))
	{
		cS3DVector2_00597140 extent = ParseVector2_00597140((*arguments)[gArgumentIndices_00597140[0]]);
		cS3DVector3_00597140 size(extent.x, 0.0f, extent.y);
		box_00597140.min = -size;
		box_00597140.max = size;
		if (gArgumentIndices_00597140.size() > 1)
			box_00597140 += ParseVector3_00597140((*arguments)[gArgumentIndices_00597140[1]]);
	}
	else if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "cube", 1))
	{
		float extent = ParseFloat_00597140((*arguments)[gArgumentIndices_00597140[0]]);
		cS3DVector3_00597140 size(extent, extent, extent);
		box_00597140.min = -size;
		box_00597140.max = size;
		if (gArgumentIndices_00597140.size() > 1)
			box_00597140 += ParseVector3_00597140((*arguments)[gArgumentIndices_00597140[1]]);
	}
	else if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "box", 1))
	{
		cS3DVector3_00597140 size = ParseVector3_00597140((*arguments)[gArgumentIndices_00597140[0]]);
		box_00597140.min = -size;
		box_00597140.max = size;
		if (gArgumentIndices_00597140.size() > 1)
			box_00597140 += ParseVector3_00597140((*arguments)[gArgumentIndices_00597140[1]]);
	}
	else if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "dice", 1))
	{
		description->diceSize = ParseFloat_00597140((*arguments)[gArgumentIndices_00597140[0]]);
		box_00597140.min = cS3DVector3_00597140(UnsetValue_00597140());
		box_00597140.max = cS3DVector3_00597140(UnsetValue_00597140());
	}
	else if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "model", 0))
	{
		description->flags |= 0x40;
	}
	else if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "modelBase", 0))
	{
		description->flags |= 0x80;
	}
	else if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "city", 0))
	{
		description->flags |= 0x1000;
		if (gArgumentIndices_00597140.size() > 0)
		{
			cS3DVector2_00597140 heights = ParseHeightRange_00597140(arguments, &gArgumentIndices_00597140);
			box_00597140.min.y = heights.x;
			box_00597140.max.y = heights.y;
		}
	}
	else if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "cityWindySide", 0))
	{
		description->flags |= 0x1000;
		description->flags |= 0x2000;
		if (gArgumentIndices_00597140.size() > 0)
		{
			cS3DVector2_00597140 heights = ParseHeightRange_00597140(arguments, &gArgumentIndices_00597140);
			box_00597140.min.y = heights.x;
			box_00597140.max.y = heights.y;
		}
	}
	// in this order in the binary
	description->sourceBox.max = box_00597140.max;
	description->sourceBox.min = box_00597140.min;

	if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "scaleParticles", 0))
		description->flags |= 0x400000;
	if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "pinToTerrain", 0))
		description->flags |= 0x4000;
	if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "pinToWater", 0))
		description->flags |= 0x8000;
	if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "terrainOnly", 0))
	{
		description->flags |= 0x10000;
		description->minHeight = 0.0f;
	}
	if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "waterOnly", 0))
	{
		description->flags |= 0x10000;
		description->maxHeight = 0.0f;
	}
	if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "seaOnly", 0))
	{
		description->flags |= 0x10000;
		description->maxHeight = 0.0f;
		description->flags |= 0x20000;
	}
	if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "lakeOnly", 0))
	{
		description->flags |= 0x10000;
		description->maxHeight = 0.0f;
		description->flags |= 0x40000;
	}
	if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "belowHeight", 1))
	{
		description->flags |= 0x10000;
		description->maxHeight = ParseFloat_00597140((*arguments)[gArgumentIndices_00597140[0]]);
	}
	if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "aboveHeight", 1))
	{
		description->flags |= 0x10000;
		description->minHeight = ParseFloat_00597140((*arguments)[gArgumentIndices_00597140[0]]);
	}
	if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "heightRange", 2))
	{
		description->flags |= 0x10000;
		description->minHeight = ParseFloat_00597140((*arguments)[gArgumentIndices_00597140[0]]);
		description->maxHeight = ParseFloat_00597140((*arguments)[gArgumentIndices_00597140[1]]);
	}
	if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "killOutsideCity", 0))
		description->flags |= 0x800;
	if (FindSwitchArguments_00597140(&gArgumentIndices_00597140, arguments, "resetIncoming", 0))
		description->moreFlags |= 0x200;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
