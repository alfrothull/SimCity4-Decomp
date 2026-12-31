#include "cS3DVector2.h"

extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
extern "C" double fabs(double);
#pragma intrinsic(fabs)
#pragma code_seg(".text$005D7420")
char FUN_005d7420_005D7420(float *a, float *d1, float *c, float *d2, float *out)
{
    if (out) {
        cS3DVector2 diff = *(cS3DVector2*)c - *(cS3DVector2*)a;
        float dx = diff.x, dy = diff.y;
        float nx = -d2[1];
        float ny = d2[0];
        float den = nx * d1[0] + ny * d1[1];
        if ((float)fabs(den) < 0.01f) return 0;
        float t = (nx * dx + ny * dy) / den;
        out[0] = d1[0] * t + a[0];
        out[1] = d1[1] * t + a[1];
        return 1;
    }
    if ((float)fabs(d2[0] - d1[0]) > 0.01f && (float)fabs(d2[1] - d1[1]) > 0.01f) return 1;
    return 0;
}
#pragma code_seg()

// Inner side of the edge from edgeStart to edgeEnd.
inline bool IsInside_005D7800(const cS3DVector2 &point, const cS3DVector2 *edgeStart, const cS3DVector2 *edgeEnd)
{
	return (edgeEnd->y - edgeStart->y) * (point.x - edgeStart->x)
		- (edgeEnd->x - edgeStart->x) * (point.y - edgeStart->y) >= 0.0f;
}

inline void AddPoint_005D7800(cS3DVector2 *output, int maxOutput, int *outputCount, const float *point)
{
	if (*outputCount < maxOutput)
	{
		output[*outputCount].x = point[0];
		output[*outputCount].y = point[1];
		++*outputCount;
	}
}

#pragma code_seg(".text$005D7800")
// Sutherland-Hodgman polygon clipping (a published algorithm), one clip edge; written from the binary.
// Clips the polygon to the inner side of the edge from edgeStart to edgeEnd: keeps the points inside, adds one where a side crosses the edge.
void ClipPolygonToEdge2D_005D7800(const cS3DVector2 *edgeStart, const cS3DVector2 *edgeEnd, const cS3DVector2 *points, int pointCount,
	cS3DVector2 *output, int maxOutput, int *outputCount)
{
	*outputCount = 0;
	if (pointCount > 0)
	{
		float edge[2], side[2], hit[2];
		float edgeX = edgeEnd->x - edgeStart->x;
		edge[0] = edgeX;
		float edgeY = edgeEnd->y - edgeStart->y;
		edge[1] = edgeY;
		int previous = pointCount - 1;
		bool previousInside = (points[previous].x - edgeStart->x) * edgeY - (points[previous].y - edgeStart->y) * edgeX >= 0.0f;
		for (int i = 0; i < pointCount; ++i)
		{
			bool inside = IsInside_005D7800(points[i], edgeStart, edgeEnd);
			if (inside)
			{
				if (previousInside)
				{
					AddPoint_005D7800(output, maxOutput, outputCount, &points[i].x);
				}
				else
				{
					side[0] = points[i].x - points[previous].x;
					side[1] = points[i].y - points[previous].y;
					FUN_005d7420_005D7420((float *)&points[previous], side, (float *)edgeStart, edge, hit);
					AddPoint_005D7800(output, maxOutput, outputCount, hit);
					AddPoint_005D7800(output, maxOutput, outputCount, &points[i].x);
				}
			}
			else if (previousInside)
			{
				side[0] = points[i].x - points[previous].x;
				side[1] = points[i].y - points[previous].y;
				FUN_005d7420_005D7420((float *)&points[previous], side, (float *)edgeStart, edge, hit);
				AddPoint_005D7800(output, maxOutput, outputCount, hit);
			}
			previousInside = inside;
			previous = i;
		}
	}
}
#pragma code_seg()
