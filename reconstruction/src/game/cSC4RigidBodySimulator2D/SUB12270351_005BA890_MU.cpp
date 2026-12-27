extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
struct V2_005BA890 {
    float x, y;
    V2_005BA890() {}
    V2_005BA890(float a, float b) : x(a), y(b) {}
    V2_005BA890(const V2_005BA890& o) : x(o.x), y(o.y) {}
    V2_005BA890& operator=(const V2_005BA890& o) { x = o.x; y = o.y; return *this; }
    V2_005BA890 operator-(const V2_005BA890& o) const { return V2_005BA890(x - o.x, y - o.y); }
    V2_005BA890 operator+(const V2_005BA890& o) const { return V2_005BA890(x + o.x, y + o.y); }
    V2_005BA890 operator*(float f) const { return V2_005BA890(x * f, y * f); }
    V2_005BA890& operator+=(const V2_005BA890& o) { x += o.x; y += o.y; return *this; }
    V2_005BA890& operator-=(const V2_005BA890& o) { x -= o.x; y -= o.y; return *this; }
    V2_005BA890& operator*=(float f) { x *= f; y *= f; return *this; }
    void SetLength(float len) { float l2 = x * x + y * y; if (l2 > 0.0f) { float l = (float)sqrt(l2); *this *= len / l; } }
    void Normalize() { float l2 = x * x + y * y; if (l2 > 0.0f) { *this *= 1.0f / (float)sqrt(l2); } }
    V2_005BA890 Perp() const { return V2_005BA890(-y, x); }
    float Dot(const V2_005BA890& o) const { return x * o.x + y * o.y; }
};
struct Body_005BA890 {
    V2_005BA890 pos;
    V2_005BA890 vel;
    float f10[3];
    float w;
    char pad_0x20[0xc];
    float invMass;      // +0x2c
    char pad_0x30[0x38];
    float invInertia;   // +0x68
    float GetInvInertia() const { return invInertia; }
};
class cRZRandom_005BA890
{
public:
    cRZRandom_005BA890(unsigned int startSeed);
protected:
    unsigned int integerSeed;
    unsigned int doubleSeed;
    int hasSavedGaussianNoise;
    double savedGaussianNoise;
};
V2_005BA890 __cdecl FUN_005ba180_005BA890(Body_005BA890 *a, Body_005BA890 *b, V2_005BA890 *p);
V2_005BA890 __cdecl FUN_0080b680_005BA890(cRZRandom_005BA890 *rng_005BA890);
#pragma code_seg(".text$005BA890")
void __cdecl FUN_005ba890_005BA890(Body_005BA890 *a, Body_005BA890 *b, V2_005BA890 *n, V2_005BA890 *p, V2_005BA890 *v)
{
    V2_005BA890 ra = *p - a->pos;
    V2_005BA890 rap = ra.Perp();
    V2_005BA890 rb = *p - b->pos;
    V2_005BA890 rbp = rb.Perp();
    V2_005BA890 vrel = FUN_005ba180_005BA890(b, a, p) + *v;
    float ca = rap.Dot(*n);
    float cb = rbp.Dot(*n);
    float vn = vrel.Dot(*n);
    float j = (vn * -1.4f) /
        (n->Dot(*n) * (a->invMass + b->invMass) + cb * b->GetInvInertia() * cb + ca * a->GetInvInertia() * ca);
    if (j < 0.0f)
        j -= 0.0001f;
    else
        j += 0.0001f;
    V2_005BA890 ia = *n * (j * a->invMass);
    a->vel += ia;
    V2_005BA890 ib = *n * (j * b->invMass);
    b->vel -= ib;
    a->w += rap.Dot(*n) * a->GetInvInertia() * j;
    b->w -= rbp.Dot(*n) * b->GetInvInertia() * j;
    V2_005BA890 d = a->pos - b->pos;
    float dist = (float)sqrt(d.Dot(d));
    if (dist < 4.0f)
    {
        if (dist == 0.0f)
        {
            cRZRandom_005BA890 rng_005BA890(-1);
            d = FUN_0080b680_005BA890(&rng_005BA890);
        }
        V2_005BA890 push = d;
        push.SetLength(4.0f - dist);
        d.Normalize();
        a->vel += d;
        a->pos += push;
        b->vel -= d;
        b->pos -= push;
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
