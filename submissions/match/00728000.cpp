// vector<pair of 2D vectors>::_M_fill_insert: resize (0x00728AE0) calls it while the weather simulator reads old save
// games (0x0072921C); 0x005DA4F0 reads each half of an element as two floats.
#include <vector>
struct Vector2_00728000
{
    float x, y;
    Vector2_00728000() : x(0.0f), y(0.0f) {}
    Vector2_00728000(const Vector2_00728000 &other) : x(other.x), y(other.y) {}
};
struct VectorPair_00728000
{
    Vector2_00728000 first, second;
};
template class std::vector<VectorPair_00728000>;
// @place 00728000 ?_M_fill_insert@?$vector@UVectorPair_00728000@@V?$allocator@UVectorPair_00728000@@@_STL@@@_STL@@QAEXPAUVectorPair_00728000@@IABU3@@Z
// submitted: alfrothull; model claude-opus-5-6
