// cSC4WatercraftManager_00568C10: first other automaton whose radius reaches the position
#include <list>
#include <math.h>
extern float DAT_00b22a80_00568C10;                                     // fill value of an unset vector component
extern float DAT_00b0a158_00568C10;
struct cS3DVector3_00568C10
{
	float x, y, z;
	cS3DVector3_00568C10() : x(DAT_00b22a80_00568C10), y(DAT_00b22a80_00568C10), z(DAT_00b22a80_00568C10) {}
};
class cSC4Automaton_00568C10
{
public:
	virtual void vfn_0x00_00568C10(); virtual void vfn_0x04_00568C10(); virtual void vfn_0x08_00568C10(); virtual void vfn_0x0c_00568C10(); virtual void vfn_0x10_00568C10(); virtual void vfn_0x14_00568C10(); virtual void vfn_0x18_00568C10(); virtual void GetPosition(cS3DVector3_00568C10 *position);
	virtual void vfn_0x20_00568C10(); virtual void vfn_0x24_00568C10(); virtual void vfn_0x28_00568C10(); virtual void vfn_0x2c_00568C10(); virtual void vfn_0x30_00568C10(); virtual void vfn_0x34_00568C10(); virtual void vfn_0x38_00568C10(); virtual void vfn_0x3c_00568C10(); virtual void vfn_0x40_00568C10(); virtual float GetRadius();
};
// null-safe access to a list element, expanded in the loop: the binary copies the element and tests the copy again
inline cSC4Automaton_00568C10 *GetAutomaton_00568C10(cSC4Automaton_00568C10 *const &element)
{
	if (element)
		return element;
	return 0;
}
#pragma code_seg(".text$00568C10")

class cSC4WatercraftManager_00568C10 { public: cSC4Automaton_00568C10 *FindOverlapping(cS3DVector3_00568C10 position, cSC4Automaton_00568C10 *skip); char pad_0x00[0x44]; std::list<cSC4Automaton_00568C10 *> mWatercraft; };
cSC4Automaton_00568C10 *cSC4WatercraftManager_00568C10::FindOverlapping(cS3DVector3_00568C10 position, cSC4Automaton_00568C10 *skip)
{
	for (std::list<cSC4Automaton_00568C10 *>::iterator it = mWatercraft.begin(); it != mWatercraft.end(); ++it)
	{
		if (*it)
		{
			cSC4Automaton_00568C10 *craft = GetAutomaton_00568C10(*it);
			cS3DVector3_00568C10 other;
			if (craft && craft != skip)
			{
				craft->GetPosition(&other);
				float dx = position.x - other.x;
				float dy = position.y - other.y;
				float dz = position.z - other.z;
				float distance = (float)sqrt(dx * dx + dy * dy + dz * dz);
				if (distance < craft->GetRadius() * DAT_00b0a158_00568C10)
					return craft;
			}
		}
	}
	return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
