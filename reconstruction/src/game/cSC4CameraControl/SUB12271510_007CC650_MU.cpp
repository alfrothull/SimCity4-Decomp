// flags:
// cSC4CameraControl_007CC650::ClampScrollToBounds (0x7CC650): keeps a scroll from "from" to "to" inside the convex scroll bounds,
// sliding along the first edge that is hit. Member names inferred.
#include <vector>
#include "cS3DVector2.h"

extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
extern float DAT_00b0dc3c_007CC650;                                     // 1.0f
inline void Normalize(cS3DVector2 &v) { v *= DAT_00b0dc3c_007CC650 / v.Length(); }

class cSC4CameraControl_007CC650
{
public:
	void ClampScrollToBounds(const cS3DVector2 *from, const cS3DVector2 *to, cS3DVector2 *result);
private:
	char pad_0x000[0x148];
	bool scrollBoundsEnabled;                                  // +0x148
	std::vector<cS3DVector2> scrollBounds;                     // +0x14c
};
#pragma code_seg(".text$007CC650")
void cSC4CameraControl_007CC650::ClampScrollToBounds(const cS3DVector2 *from, const cS3DVector2 *to, cS3DVector2 *result)
{
	if (!scrollBoundsEnabled)
	{
		*result = *to;
		return;
	}
	if (scrollBounds.empty())
	{
		*result = *to;
		return;
	}
	cS3DVector2 start = *from;
	cS3DVector2 end = *to;
	bool hitForward = false;
	bool hitBackward = false;
	unsigned int pass = 0;
	if (pass < scrollBounds.size())
	{
		do
		{
			float nearest = 1.0f;
			const cS3DVector2 *edgeStart = 0;
			const cS3DVector2 *edgeEnd = 0;
			const cS3DVector2 *corner = &scrollBounds.back();
			for (unsigned int i = 0; i < scrollBounds.size(); ++i)
			{
				const cS3DVector2 *previous = corner;
				corner = &scrollBounds[i];
				cS3DVector2 edge = *previous - *corner;
				float length = edge.Length();
				if (length < 1e-08)
					continue;
				cS3DVector2 normal(edge.y / length, -edge.x / length);
				float distance = normal.Dot(*previous);
				float endDistance = normal.Dot(end) - distance;
				if (endDistance > 0.0f)
					continue;
				float startDistance = normal.Dot(start) - distance;
				if (startDistance <= endDistance)
					continue;
				float t = startDistance / (startDistance - endDistance);
				if (t < nearest)
				{
					nearest = t;
					edgeStart = previous;
					edgeEnd = corner;
				}
			}
			if (!edgeStart)
			{
				*result = end;
				break;
			}
			float t = nearest < 0.001f ? 0.0f : nearest - 0.0001f;
			cS3DVector2 rest = (end - start) * (float)(1.0 - t);
			cS3DVector2 hit = end - rest;
			start = hit;
			cS3DVector2 direction = *edgeEnd - *edgeStart;
			bool hitBefore;
			if ((*to - *from).Dot(direction) < 0.0f)
			{
				hitBackward = true;
				hitBefore = hitForward;
			}
			else
			{
				hitForward = true;
				hitBefore = hitBackward;
			}
			if (hitBefore)
			{
				*result = hit;
				break;
			}
			Normalize(direction);
			end = hit + direction * direction.Dot(rest);
			++pass;
		} while (pass < scrollBounds.size());
	}
	if (pass == scrollBounds.size())
		*result = *from;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
