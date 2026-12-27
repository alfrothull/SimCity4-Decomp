// flags: icl

#pragma code_seg(".text$00A5EAA0")
#include <stdlib.h>
#include <math.h>

// End point pair (8 bits, low bits clear) whose blend gives a colour value
struct SolidEntry { unsigned char used, end[2]; };

// Fits one solid colour with a DXT block. The first call builds, for every value 0..255, channel (565) and blend (end point 0,
// 1/2 of both, 1/3 of end point 0) the closest pair of end points. Then every blend allowed by *levels is tried: per channel the
// nearest value with a table entry above and below the colour is measured against all points, and the blend with the smallest error
// wins. weights scales the channels of points. Writes the 565 end points, one index for all points and, unless blend 0 won, the
// number of levels; returns the squared error.

extern "C" double FitSolidColour(int *levels, int count, double (*points)[3], double *weights, int (*ends)[3], int *indexes)
{
    static int bits[3] = { 5, 6, 5 };
    static int blend[3][4] = { { 1, 0, 0, 1 }, { 1, 1, 0, 2 }, { 1, 2, 1, 3 } };
    static SolidEntry table[256][3][3];
    static double error[3];                                   // per blend
    static double tryError[2];
    static int initialised;
    int tryValue[2];                                          // the values above (step 1) and below (step -1)
    int best[3][3];
    int i, j, c, k, t, step, value;

    if (!initialised) {
        initialised = 1;
        for (c = 0; c < 3; c++) {
            for (i = (1 << bits[c]) - 1; i >= 0; i--) {
                for (j = (1 << bits[c]) - 1; j >= 0; j--) {
                    // end points expanded to 8 bits
                    int first = (i << (8 - bits[c])) | (i >> (2 * bits[c] - 8));
                    int second = (j << (8 - bits[c])) | (j >> (2 * bits[c] - 8));
                    for (k = 0; k < 3; k++) {
                        value = (blend[k][0] * first + blend[k][1] * second + blend[k][2]) / blend[k][3];
                        if (!table[value][c][k].used
                            || abs(table[value][c][k].end[1] - table[value][c][k].end[0]) > abs(second - first)) {
                            table[value][c][k].used = 1;
                            table[value][c][k].end[0] = i << (8 - bits[c]);
                            table[value][c][k].end[1] = j << (8 - bits[c]);
                        }
                    }
                }
            }
        }
    }

    for (k = 0; k < *levels - 1; k++) {
        error[k] = 0.0;
        for (c = 0; c < 3; c++) {
            int nearest = (int)floor(points[0][c] * 255.0 / weights[c] + 0.5);
            nearest = nearest < 0 ? 0 : nearest >= 256 ? 255 : nearest;
            step = 1;
            for (t = 0; t < 2; t++, step = -step) {
                value = nearest;
                if (!table[nearest][c][k].used || step * (points[0][c] * 255.0 / weights[c] - nearest) > 0.0) {
                    value = nearest + step;
                    value = value < 0 ? 0 : value >= 256 ? 255 : value;
                    while (!table[value][c][k].used)
                        value += step;
                }
                tryError[t] = 0.0;
                for (i = 0; i < count; i++) {
                    double d = value * weights[c] - points[i][c] * 255.0;
                    tryError[t] += d * d;
                }
                tryValue[t] = value;
            }
            if (tryError[0] < tryError[1]) {
                error[k] += tryError[0];
                best[c][k] = tryValue[0];
            } else if (tryError[0] > tryError[1]) {
                error[k] += tryError[1];
                best[c][k] = tryValue[1];
            } else {
                error[k] += tryError[1];
                best[c][k] = nearest & 1 ? tryValue[0] : tryValue[1];
            }
        }
    }

    if (*levels == 4)
        k = error[0] <= error[1] ? (error[0] <= error[2] ? 0 : 2) : (error[1] <= error[2] ? 1 : 2);
    else if (*levels == 3)
        k = error[0] <= error[1] ? 0 : 1;

    for (c = 0; c < 3; c++)
        for (t = 0; t < 2; t++)
            ends[t][c] = table[best[c][k]][c][k].end[t] >> (8 - bits[c]);
    for (i = 0; i < count; i++)
        indexes[i] = k + 1;
    if (k != 0)
        *levels = k + 2;
    return error[k];
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
