#include <math.h>
#include <vector>
#include <hash_map>
#pragma intrinsic(sqrt)
extern const float g_one_b09fe8_0053F360;     // 0x00B09FE8 (1.0f)
struct cS3DVector3_0053F360
{
	float x, y, z;
	cS3DVector3_0053F360() {}
	cS3DVector3_0053F360(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_0053F360(const cS3DVector3_0053F360 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3_0053F360 &operator=(const cS3DVector3_0053F360 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3_0053F360 operator*(float s) const { return cS3DVector3_0053F360(x * s, y * s, z * s); }
	cS3DVector3_0053F360 operator+(const cS3DVector3_0053F360 &o) const { return cS3DVector3_0053F360(x + o.x, y + o.y, z + o.z); }
	cS3DVector3_0053F360 operator-(const cS3DVector3_0053F360 &o) const { return cS3DVector3_0053F360(x - o.x, y - o.y, z - o.z); }
	float Length() const { return (float)sqrt(z * z + y * y + x * x); }
	float Dot(const cS3DVector3_0053F360 &o) const { return z * o.z + y * o.y + x * o.x; }
	void Normalize() { float inverse = g_one_b09fe8_0053F360 / Length(); x *= inverse; y *= inverse; z *= inverse; }
	cS3DVector3_0053F360 Normalized() const { float inverse = g_one_b09fe8_0053F360 / Length(); return cS3DVector3_0053F360(x * inverse, y * inverse, z * inverse); }
};
struct cS3DVector2_0053F360 { float x, y; cS3DVector2_0053F360() {} cS3DVector2_0053F360(float x_, float y_) : x(x_), y(y_) {} };
struct PathEntry_0053F360 { std::vector<cS3DVector3_0053F360> points; float length; unsigned char flags; };
typedef std::hash_map<unsigned long, PathEntry_0053F360> PathMap_0053F360;
bool SegmentsIntersect_0053F360(const cS3DVector2_0053F360 &a, const cS3DVector2_0053F360 &b, const cS3DVector2_0053F360 &c, const cS3DVector2_0053F360 &d, cS3DVector2_0053F360 &hit);   // 0x005D74D0
float Distance_0053F360(const cS3DVector2_0053F360 &a, const cS3DVector2_0053F360 &b);                                                                          // 0x005D76A0
struct cSC4PathInfo_0053F360
{
	char pad_0x0[0x1c];
	PathMap_0053F360 paths;                       // +0x1c
	bool GetPathIntersection(unsigned long id, const cS3DVector3_0053F360 &start, const cS3DVector3_0053F360 &direction, float minDot, cS3DVector3_0053F360 &outPoint, unsigned long &outID, int &outSegment) const;
};
#pragma code_seg(".text$0053F360")
bool cSC4PathInfo_0053F360::GetPathIntersection(unsigned long id, const cS3DVector3_0053F360 &start, const cS3DVector3_0053F360 &direction, float minDot, cS3DVector3_0053F360 &outPoint, unsigned long &outID, int &outSegment) const
{
	cS3DVector2_0053F360 from(start.x, start.z);
	bool found = false;
	float best = 3.4028235e38f;
	cS3DVector3_0053F360 point = direction * 16.0f * 3.0f;
	point = point + start;
	cS3DVector2_0053F360 to(point.x, point.z);
	PathMap_0053F360::const_iterator it;
	it = paths.find(id);
	if (it == paths.end())
		return false;
	cS3DVector3_0053F360 ownHeading = ((*it).second.points.back() - (*it).second.points.front()).Normalized();
	unsigned long bestID;
	for (it = paths.begin(); it != paths.end(); ++it)
	{
		unsigned long key = (*it).first;
		if (key != id && (key & 0xf0000000) == (id & 0xf0000000) && (key & 0x0f000000) == (id & 0x0f000000))
		{
			const std::vector<cS3DVector3_0053F360> &points = (*it).second.points;
			cS3DVector3_0053F360 heading = points.back() - points.front();
			heading.Normalize();
			if (!(heading.Dot(ownHeading) < minDot))
			{
				std::vector<cS3DVector3_0053F360>::const_iterator next = points.begin();
				cS3DVector3_0053F360 previous = *next;
				++next;
				cS3DVector2_0053F360 a, b, hit;
				for (int segment = 0; next != points.end(); ++next, ++segment)
				{
					cS3DVector3_0053F360 current = *next;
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
