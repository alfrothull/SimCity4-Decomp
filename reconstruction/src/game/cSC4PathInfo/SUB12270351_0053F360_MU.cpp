#include <math.h>
#include <vector>
#include <hash_map>
#pragma intrinsic(sqrt)
#include "cS3DVector3.h"
#include "cS3DVector2.h"

extern const float g_one_b09fe8_0053F360;     // 0x00B09FE8 (1.0f)
inline void Normalize(cS3DVector3 &v) { float inverse = g_one_b09fe8_0053F360 / v.Length(); v.x *= inverse; v.y *= inverse; v.z *= inverse; }
inline cS3DVector3 Normalized(const cS3DVector3 &v) { float inverse = g_one_b09fe8_0053F360 / v.Length(); return cS3DVector3(v.x * inverse, v.y * inverse, v.z * inverse); }
struct PathEntry_0053F360 { std::vector<cS3DVector3> points; float length; unsigned char flags; };
typedef std::hash_map<unsigned long, PathEntry_0053F360> PathMap_0053F360;
bool SegmentsIntersect_0053F360(const cS3DVector2 &a, const cS3DVector2 &b, const cS3DVector2 &c, const cS3DVector2 &d, cS3DVector2 &hit);   // 0x005D74D0
float Distance_0053F360(const cS3DVector2 &a, const cS3DVector2 &b);                                                                          // 0x005D76A0
struct cSC4PathInfo_0053F360
{
	char pad_0x0[0x1c];
	PathMap_0053F360 paths;                       // +0x1c
	bool GetPathIntersection(unsigned long id, const cS3DVector3 &start, const cS3DVector3 &direction, float minDot, cS3DVector3 &outPoint, unsigned long &outID, int &outSegment) const;
};
#pragma code_seg(".text$0053F360")
bool cSC4PathInfo_0053F360::GetPathIntersection(unsigned long id, const cS3DVector3 &start, const cS3DVector3 &direction, float minDot, cS3DVector3 &outPoint, unsigned long &outID, int &outSegment) const
{
	cS3DVector2 from(start.x, start.z);
	bool found = false;
	float best = 3.4028235e38f;
	cS3DVector3 point = direction * 16.0f * 3.0f;
	point = point + start;
	cS3DVector2 to(point.x, point.z);
	PathMap_0053F360::const_iterator it;
	it = paths.find(id);
	if (it == paths.end())
		return false;
	cS3DVector3 ownHeading = Normalized(((*it).second.points.back() - (*it).second.points.front()));
	unsigned long bestID;
	for (it = paths.begin(); it != paths.end(); ++it)
	{
		unsigned long key = (*it).first;
		if (key != id && (key & 0xf0000000) == (id & 0xf0000000) && (key & 0x0f000000) == (id & 0x0f000000))
		{
			const std::vector<cS3DVector3> &points = (*it).second.points;
			cS3DVector3 heading = points.back() - points.front();
			Normalize(heading);
			if (!(heading.Dot(ownHeading) < minDot))
			{
				std::vector<cS3DVector3>::const_iterator next = points.begin();
				cS3DVector3 previous = *next;
				++next;
				cS3DVector2 a, b, hit;
				for (int segment = 0; next != points.end(); ++next, ++segment)
				{
					cS3DVector3 current = *next;
					a.x = previous.x;
					a.y = previous.z;
					b.x = current.x;
					b.y = current.z;
					if (SegmentsIntersect_0053F360(a, b, from, to, hit))
					{
						float distance = Distance_0053F360(hit, from);
						if (distance < best)
						{
							best = distance;
							point.x = hit.x;
							point.y = start.y;
							point.z = hit.y;
							bestID = key;
							outSegment = segment;
							found = true;
						}
					}
					previous = current;
				}
			}
		}
	}
	if (found)
	{
		outID = bestID;
		outPoint = point;
	}
	return found;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
