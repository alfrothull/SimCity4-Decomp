// 00515E60: cSC4AutomataGenerator_00515E60::DoAnimationTick(float, unsigned long, const tControllerTime_00515E60 &) (class tables).
// The copy of the current time is the same class as the elapsed time (inferred: same two fields, same copy).
//@@block 00515E60
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
class tControllerTime_00515E60
{
public:
	float hours;            // +0x00
	unsigned short days;    // +0x04
	tControllerTime_00515E60() {}
	tControllerTime_00515E60(const tControllerTime_00515E60 &other) : hours(other.hours), days(other.days) {}
	void AddHours_00515E60(float amount);   // 0x00515080
	// codegen-only: __forceinline; as a plain in-class function cl calls it (rel 0.230), the original has it expanded
	// through a pointer to the member (add word [edi+4], cx at 0x00515ED9)
	__forceinline void Add(const tControllerTime_00515E60 &other) { AddHours_00515E60(other.hours); days += other.days; }
	void Clear() { hours = 0.0f; days = 0; }
	void Set(float amount) { Clear(); AddHours_00515E60(amount); }
};
struct Curve5E6_00515E60 { float Get_005f4250(float); };
struct Rnd5E6_00515E60 { double RandomDoubleUniform_0091372e(); };
struct Type5E6_00515E60 { char p0[0x24]; Curve5E6_00515E60 curve; char p25[0x34 - 0x25]; unsigned mask; char p38[0x98 - 0x38]; float rate; int unit; int pa0; float prob; };
struct cISC4AutomataControllerManager_00515E60 { V16 V4 V4 virtual tControllerTime_00515E60 *GetControllerTime(); };
struct cISC4City_00515E60 { V16 V16 V4 V4 V4 V1 V1 V1 virtual cISC4AutomataControllerManager_00515E60 *GetAutomataControllerManager(); };
extern cISC4City_00515E60 *DAT_00b43cec_00515E60;
char __cdecl FUN_0054dd00_00515E60(int);
bool operator<(const tControllerTime_00515E60 &a, const tControllerTime_00515E60 &b);   // compare, 0x00515250
struct cSC4AutomataGenerator_00515E60 {
    V4 V4 V4 virtual char Has_00515E60(int); V16 V4 V1 V1 virtual char Off_00515E60(); V4 V1 virtual void TriggerGenerator_00515E60(const tControllerTime_00515E60 &, float);
    char p4[0xc]; Type5E6_00515E60 *type; char p14[0x48 - 0x14]; unsigned count; char p4c[0x60 - 0x4c]; Rnd5E6_00515E60 rnd; char p61[0x78 - 0x61];
    tControllerTime_00515E60 accumulated; tControllerTime_00515E60 next;
    void Base_00514d90_00515E60(int, int, const tControllerTime_00515E60 &);
    unsigned Max_00515220_00515E60(Type5E6_00515E60 *);
    void DoAnimationTick(int a, int b, const tControllerTime_00515E60 &dt);
};
#pragma code_seg(".text$00515E60")
void cSC4AutomataGenerator_00515E60::DoAnimationTick(int a, int b, const tControllerTime_00515E60 &elapsed)
{
	Base_00514d90_00515E60(a, b, elapsed);
	if (Off_00515E60() || Has_00515E60(0x400) || !Has_00515E60(4) || !FUN_0054dd00_00515E60(7))
		return;
	accumulated.Add(elapsed);
	if (!(accumulated < next))
		return;
	Type5E6_00515E60 *t = type;
	if (count < Max_00515220_00515E60(t))
	{
		tControllerTime_00515E60 now(*DAT_00b43cec_00515E60->GetAutomataControllerManager()->GetControllerTime());
		if (t->mask & (1 << now.days))
		{
			float rate = t->curve.Get_005f4250(now.hours);
			float roll = (float)rnd.RandomDoubleUniform_0091372e();
			if ((float)fabs(rate) > 0.0f && roll <= t->prob)
				TriggerGenerator_00515E60(now, rate);
		}
	}
	float interval = 0.0f;
	switch (t->unit)
	{
	case 0: interval = 0.016666668f / t->rate; break;
	case 1: interval = 1.0f / t->rate; break;
	case 2: interval = 24.0f / t->rate; break;
	case 3: interval = 168.0f / t->rate; break;
	}
	next.Set(interval);
	accumulated.Clear();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
