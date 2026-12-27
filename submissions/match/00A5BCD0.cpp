// flags: icl
#include <math.h>

#pragma code_seg(".text$00A5BCD0")
// Finds the two points that are farthest apart and returns the unit vector from the second to the first in axis.
extern "C" void FindLongestAxis(int count, double (*points)[3], double *axis)
{
    static double distSq;
    static double invLength;
    int i, j, first = 0, second = 0;
    double maxDistSq = 0.0, dx, dy, dz;

    for (i = 0; i < count; i++) {
        for (j = i; j < count; j++) {
            dx = points[i][0] - points[j][0];
            dy = points[i][1] - points[j][1];
            dz = points[i][2] - points[j][2];
            distSq = dx * dx + dy * dy + dz * dz;
            if (distSq > maxDistSq) {
                maxDistSq = distSq;
                first = i;
                second = j;
            }
        }
    }
    invLength = 1.0 / sqrt(maxDistSq);
    axis[0] = (points[first][0] - points[second][0]) * invLength;
    axis[1] = (points[first][1] - points[second][1]) * invLength;
    axis[2] = (points[first][2] - points[second][2]) * invLength;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
