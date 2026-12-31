#include "cRZString.h"
#include <vector>
#include "cS3DVector3.h"
#include "cISC4AutomataController.h"
#include "cISC4AutomataControllerManager.h"
#include "cISC4City.h"
#include "cISTETerrain.h"
struct cS3DVector2_00576580 { float x, y; cS3DVector2_00576580() : x(0.0f), y(0.0f) {} };
extern cISC4City *DAT_00b43cec_00576580;
extern float DAT_00b0a1ac_00576580;
extern float DAT_00a9e050_00576580;
extern float DAT_00a85074_00576580;
extern float DAT_00b22ae0_00576580;
extern const char *DAT_00b0a198_00576580;
struct tFaultFront_00576580 { bool active; cS3DVector2_00576580 point; };
class cSC4DisasterInstanceEarthquake_00576580
{
public:
    void PlaceAutomataRepulsors();

private:
    // 0x00575A30
    static void __cdecl GetPointOnCurve_00576580(const std::vector<cS3DVector2_00576580> &curve, float t, cS3DVector2_00576580 &point)
    {
        float u = DAT_00a9e050_00576580 - t;
        float uu = u * u;
        float tt = t * t;
        float uuu = uu * u;
        float a = DAT_00a85074_00576580 * (uu * t);
        float b = DAT_00a85074_00576580 * (tt * u);
        float c = tt * t;
        point.x = c * curve[3].x + b * curve[2].x + a * curve[1].x + uuu * curve[0].x;
        point.y = c * curve[3].y + b * curve[2].y + a * curve[1].y + uuu * curve[0].y;
    }
    bool IsInCity_00576580(float x, float z); // 0x005755B0
    // 0x00575AC0
    bool GetNextPointsOnFaultLine_00576580(tFaultFront_00576580 *first, tFaultFront_00576580 *second)
    {
        if (firstDone && secondDone)
            return false;
        first->active = !firstDone;
        second->active = !secondDone;
        if (first->active) {
            GetPointOnCurve_00576580(firstLine, distance, first->point);
            if (!IsInCity_00576580(first->point.x, first->point.y)) {
                first->active = false;
                firstDone = true;
            }
        }
        if (second->active) {
            GetPointOnCurve_00576580(secondLine, distance, second->point);
            if (!IsInCity_00576580(second->point.x, second->point.y)) {
                second->active = false;
                secondDone = true;
            }
        }
        distance = step + distance;
        return true;
    }
    // 0x00576490
    void PlaceAutomataRepulsor_00576580(cS3DVector2_00576580 *point)
    {
        cS3DVector3 position;
        position.y = DAT_00b22ae0_00576580;
        position.x = point->x;
        position.z = point->y;
        position.y = terrain->GetAltitude(position.x, position.z);
        cISC4AutomataControllerManager *manager = DAT_00b43cec_00576580->GetAutomataControllerManager();
        if (!manager)
            return;
        cISC4AutomataController *repulsor;
        {
            cRZString name(DAT_00b0a198_00576580);
            repulsor = manager->AddControllerFromTemplateName(0, name, &position.x);
        }
        if (!repulsor)
            return;
        repulsor->AddRef();
        repulsors.push_back(repulsor);
    }
    void RestartFaultLine_00576580(float speed)
    {
        firstDone = false;
        secondDone = false;
        distance = 0.0f;
        step = speed / (DAT_00b43cec_00576580->SizeX() * 3.0f);
    }

    char pad_0x00[0x1c];
    cISTETerrain *terrain;               // +0x1c
    char pad_0x20[0x28];
    std::vector<cS3DVector2_00576580> firstLine;  // +0x48
    std::vector<cS3DVector2_00576580> secondLine; // +0x54
    bool firstDone;                      // +0x60
    bool secondDone;                     // +0x61
    float step;                          // +0x64
    float distance;                      // +0x68
    char pad_0x6c[0x114 - 0x6c];
    std::vector<cISC4AutomataController *> repulsors; // +0x114
};
#pragma code_seg(".text$00576580")
// Called when the state (+0x14) becomes 1 (00576D20); our own name.
// GetNextPointsOnFaultLine_00576580, PlaceAutomataRepulsor_00576580 and GetPointOnCurve_00576580 have the bytes of the game's own functions and
// must be visible: they receive the addresses of the two fronts, and cl loads the city's vtable before it clears the
// fronts only when it knows what they do with them. StartDeformation (00575C40) restarts the fault line the same way.
void cSC4DisasterInstanceEarthquake_00576580::PlaceAutomataRepulsors()
{
    tFaultFront_00576580 first, second;
    RestartFaultLine_00576580(DAT_00b0a1ac_00576580);
    while (GetNextPointsOnFaultLine_00576580(&first, &second)) {
        if (first.active)
            PlaceAutomataRepulsor_00576580(&first.point);
        if (second.active)
            PlaceAutomataRepulsor_00576580(&second.point);
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
