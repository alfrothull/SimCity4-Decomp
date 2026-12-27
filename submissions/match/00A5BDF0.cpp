// flags: icl

#pragma code_seg(".text$00A5BDF0")
// Projects up to 16 points on axis and writes their indexes to order, smallest projection first.
// Equal projections keep their order, or are reversed when laterTiesFirst is set.
extern "C" void SortPointsAlongAxis(int count, double (*points)[3], double *axis, int *order, int laterTiesFirst)
{
    static double projection[16];
    int unused[16];
    int i, j, best;

    for (i = 0; i < count; i++) {
        projection[i] = points[i][0] * axis[0] + points[i][1] * axis[1] + points[i][2] * axis[2];
        unused[i] = 1;
    }
    if (laterTiesFirst) {
        for (i = 0; i < count; i++) {
            for (best = 0; best < count; best++)
                if (unused[best])
                    break;
            for (j = best + 1; j < count; j++)
                if (unused[j] && projection[j] <= projection[best])
                    best = j;
            unused[best] = 0;
            order[i] = best;
        }
    } else {
        for (i = 0; i < count; i++) {
            for (best = 0; best < count; best++)
                if (unused[best])
                    break;
            for (j = best + 1; j < count; j++)
                if (unused[j] && projection[j] < projection[best])
                    best = j;
            unused[best] = 0;
            order[i] = best;
        }
    }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
