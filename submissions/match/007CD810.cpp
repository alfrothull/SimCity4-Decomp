//@@block 007CD810
struct cRZMessage2Standard {
    virtual void v0(); virtual void AddRef(); virtual void Release(); virtual void v3(); virtual void v4();
    virtual void SetType(unsigned t);
    virtual void x6(); virtual void x7(); virtual void x8(); virtual void x9(); virtual void x10(); virtual void x11();
    virtual void SetC(void *p);
    virtual void y13(); virtual void y14(); virtual void y15(); virtual void y16();
    virtual void SetD(void *p);
    cRZMessage2Standard();
    void *operator new(unsigned size);
    char pad_0x04[0x28];
};
struct Svc { virtual void v0(); virtual void v1(); virtual void v2(); virtual void Add(void *m); };
struct cMessageServerPtr { Svc *p; ~cMessageServerPtr(); };   // dtor 0x004495C0
struct Sw {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void Get(unsigned a, unsigned b, void *out);
};
Sw *__cdecl F_008793EC();
struct H { void Fn_007F83F0(void *t); };
extern H *DAT_00b43dd8;
inline bool IsNaN(float f)
{
    unsigned u = *(unsigned *)&f;
    return (u & 0x7f800000) == 0x7f800000 && (u & 0x7fffff) != 0;
}
struct cS3DVector3 {
    float x, y, z;
    cS3DVector3() {}
    cS3DVector3(float newX, float newY, float newZ) : x(newX), y(newY), z(newZ) {}
    cS3DVector3 &operator=(const cS3DVector3 &other) { x = other.x; y = other.y; z = other.z; return *this; }
};
struct C {
    char p0[0xc];
    void *p0c;
    char p2[0x44 - 0x10];
    cS3DVector3 viewTargetPosition;
    cS3DVector3 field_0x50;
    char p3[0x100 - 0x5c];
    int f100;
    char p4[0x110 - 0x104];
    int f110;
    char p5[0x14c - 0x114];
    int f14c, f150;
    void M_007CC290();
    void M_007CCC60();
    bool Set(const cS3DVector3 &position);
};
#pragma code_seg(".text$007CD810")
bool C::Set(const cS3DVector3 &position)
{
    if (IsNaN(position.x))
    {
        return false;
    }
    if (IsNaN(position.y))
    {
        return false;
    }
    if (IsNaN(position.z))
    {
        return false;
    }
    if (position.x >= -100000.0f)
    {
        if (!(position.x <= 100000.0f))
        {
            return false;
        }
        if (position.y >= -100000.0f)
        {
            if (!(position.y <= 100000.0f))
            {
                return false;
            }
            if (position.z >= -100000.0f)
            {
                if (!(position.z <= 100000.0f))
                {
                    return false;
                }
                viewTargetPosition = position;
                field_0x50 = cS3DVector3(0, 0, 0);
                if (p0c)
                {
                    M_007CC290();
                    if (DAT_00b43dd8 != 0)
                    {
                        DAT_00b43dd8->Fn_007F83F0(this);
                        if (f14c == f150)
                        {
                            M_007CCC60();
                        }
                    }
                    cMessageServerPtr sp;
                    sp.p = 0;
                    Sw *sw = F_008793EC();
                    if (sw)
                    {
                        sw->Get(0x04fa845b, 0x652294c7, &sp);
                    }
                    cRZMessage2Standard *m = new cRZMessage2Standard;
                    if (m)
                    {
                        m->AddRef();
                    }
                    m->SetType(0x4a9f2ffe);
                    m->SetC(this);
                    sp.p->Add(m);
                    m->SetType(0xa6b79611);
                    m->SetC(&f100);
                    m->SetD((&f110));
                    sp.p->Add(m);
                    m->SetType(0xa6b79612);
                    sp.p->Add(m);
                    m->Release();
                }
                return true;
            }
            else
            {
                return false;
            }
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
