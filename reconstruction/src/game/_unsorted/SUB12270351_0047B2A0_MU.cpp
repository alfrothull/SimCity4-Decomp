struct Point_0047B2A0 { float x, y; Point_0047B2A0(float px, float py) : x(px), y(py) {} };
// Bounds_0047B2A0 as the game keeps them in an object: low corner first.
struct Bounds_0047B2A0 { Point_0047B2A0 low, high; };
struct BoundedObject_0047B2A0 { char pad_0x00[0x10]; Bounds_0047B2A0 bounds; };
// Local copy with the high corner first, the same copy the neighbouring 0047B310 makes.
struct Extent_0047B2A0
{
    Point_0047B2A0 high, low;
    Extent_0047B2A0(float highX, float highY, float lowX, float lowY) : high(highX, highY), low(lowX, lowY) {}
};
#pragma code_seg(".text$0047B2A0")
bool __stdcall IsInsideBounds_0047B2A0_0047B2A0(const BoundedObject_0047B2A0 *object, const Bounds_0047B2A0 *area)
{
    Extent_0047B2A0 extent_0047B2A0(object->bounds.high.x, object->bounds.high.y, object->bounds.low.x, object->bounds.low.y);
    if (extent_0047B2A0.high.x > area->high.x || area->low.x > extent_0047B2A0.low.x || area->high.y < extent_0047B2A0.high.y || area->low.y > extent_0047B2A0.low.y)
        return false;
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
