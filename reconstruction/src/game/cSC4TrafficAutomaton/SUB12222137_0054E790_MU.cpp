//@@block 0054E790
#include <math.h>
#include "cS3DVector3.h"
#include "cISC4NetworkOccupant.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
inline void Normalize(cS3DVector3 &v)
{
	float vz = v.z, vy = v.y, vx = v.x;
	float scale = 1.0f / sqrtf(vx * vx + vy * vy + vz * vz);
	v.x = scale * v.x;
	v.y = scale * v.y;
	v.z = scale * v.z;
}
class cSC4TrafficAutomaton_0054E790
{
public:
	V16 V4 V4 V4 V1 V1 V1
	virtual bool CheckAutomataFlag_0054E790(unsigned int flag);                 // +0x7c
	V64 V16 V4 V4 V1 V1
	virtual bool GetChaseVector_0054E790(cS3DVector3 *vector);     // +0x1e8
	V16 V16 V16
	virtual void vfn_0x2ac_0054E790(cISC4NetworkOccupant *network, cS3DVector3 *vector, unsigned char *edge, int arg);
	V1 V1
	virtual void vfn_0x2b8_0054E790();
	bool ApplyAttractionWeight(cISC4NetworkOccupant *network, float (*weights)[4]);
	char pad_0x04[0x94];
	int field_0x98;
	int field_0x9c;
	float mAttractionStrength;       // +0xa0
	cS3DVector3 mAttractionVector;   // +0xa4
};
#pragma code_seg(".text$0054E790")
bool cSC4TrafficAutomaton_0054E790::ApplyAttractionWeight(cISC4NetworkOccupant *network, float (*weights)[4])
{
	bool applied = false;
	if (network)
	{
		if (GetChaseVector_0054E790(&mAttractionVector))
		{
			mAttractionStrength = 100.0f;
			applied = true;
		}
		else if (field_0x98 && !CheckAutomataFlag_0054E790(0x4000))
			applied = true;
		if (applied)
		{
			vfn_0x2b8_0054E790();
			Normalize(mAttractionVector);
			unsigned char edge;
			vfn_0x2ac_0054E790(network, &mAttractionVector, &edge, 1);
			unsigned char oppositeEdge = (edge + 2) % 4;
			float share = fabsf(mAttractionStrength) * 0.01f;
			if (edge != 0xff)
			{
				for (unsigned char from = 0; from < 4; from++)
				{
					if (network->PathConnectionExists(0, from, edge))
					{
						float &opposite = weights[from][oppositeEdge];
						float moved = opposite;
						if (!(moved > 100.0f))
							moved = 100.0f;
						moved *= share;
						weights[from][edge] += moved;
						float rest = opposite - moved;
						if (!(rest > 0.0f))
							rest = 0.0f;
						opposite = rest;
					}
				}
			}
		}
	}
	return applied;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
