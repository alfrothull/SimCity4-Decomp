// cSC4RigidBodySimulator2D: helper of the box against box collision test 0x005BA2F0.
struct Vec2_005BA080
{
	float x, y;
	Vec2_005BA080() {}
	Vec2_005BA080(float x_, float y_) : x(x_), y(y_) {}
	Vec2_005BA080(const Vec2_005BA080 &o) : x(o.x), y(o.y) {}
	Vec2_005BA080 &operator=(const Vec2_005BA080 &o) { x = o.x; y = o.y; return *this; }
	Vec2_005BA080 operator-(const Vec2_005BA080 &o) const { return Vec2_005BA080(x - o.x, y - o.y); }
	Vec2_005BA080 operator-() const { return Vec2_005BA080(-x, -y); }
	Vec2_005BA080 operator+(const Vec2_005BA080 &o) const { return Vec2_005BA080(x + o.x, y + o.y); }
	Vec2_005BA080 operator*(float f) const { return Vec2_005BA080(x * f, y * f); }
};
inline float Dot_005BA080(const Vec2_005BA080 &a, const Vec2_005BA080 &b) { return a.x * b.x + a.y * b.y; }
struct Rotation2_005BA080
{
	float c, s;
	Vec2_005BA080 AxisX() const { Vec2_005BA080 r; r.x = c; r.y = s; return r; }
	Vec2_005BA080 AxisY() const { Vec2_005BA080 r; r.x = -s; r.y = c; return r; }
};
struct Body2_005BA080
{
	Vec2_005BA080 position;          // +0x0
	Vec2_005BA080 velocity;          // +0x8
	char pad_0x10[0xc];
	float spin;             // +0x1c
	Vec2_005BA080 halfSize;          // +0x20
	char pad_0x28[0x6c - 0x28];
	Rotation2_005BA080 rotation;     // +0x6c
};
// The corner of other that lies deepest in body along axis.
#pragma code_seg(".text$005BA080")
Vec2_005BA080 FindDeepestCorner_005BA080(const Body2_005BA080 *body, const Vec2_005BA080 &axis, const Body2_005BA080 *other)
{
	float distance = Dot_005BA080(other->position - body->position, axis);
	float width = other->halfSize.x;
	Vec2_005BA080 across = other->rotation.AxisX() * width;
	float height = other->halfSize.y;
	Vec2_005BA080 along = other->rotation.AxisY() * height;
	if (Dot_005BA080(across, axis) * distance > 0.0f)
		across = -across;
	if (Dot_005BA080(along, axis) * distance > 0.0f)
		along = -along;
	Vec2_005BA080 corner = across + other->position + along;
	return corner;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
