#include <string>
#include "cRZString.h"
#include "cRZTimer.h"
typedef unsigned int uint32_t;

#include <new>
#include <vector>
#include <map>
struct G1724U_00681700_00681700 { virtual void u0_00681700(); unsigned rc; G1724U_00681700_00681700(); };
struct G1724Y_00681700_00681700 : G1724U_00681700_00681700 { G1724Y_00681700_00681700() {} virtual void y0_00681700(); };
struct G1724I0_00681700_00681700 { virtual void a0_00681700(); };
struct G1724I1_00681700_00681700 { virtual void a1_00681700(); };
struct __declspec(novtable) G1724X_00681700_00681700 : G1724I0_00681700_00681700, G1724I1_00681700_00681700 { G1724Y_00681700_00681700 u8; };
struct G1724V_00681700_00681700 { int a[5]; };
struct G1724_00681700_00681700 : G1724X_00681700_00681700 {
	struct Z { unsigned v; Z() : v(0) {} } f10;
	std::vector<G1724V_00681700_00681700> v14;
	cRZString name;
	struct B { bool v; B() : v(false) {} } b34;
	std::map<int, G1724V_00681700_00681700> m38;
	int f44;
	cRZTimer tm;
	G1724_00681700_00681700();
	virtual void a0_00681700();
	virtual void a1_00681700();
};
#pragma code_seg(".text$00681700")
G1724_00681700_00681700::G1724_00681700_00681700() : name("none"), tm(5)
{
	name.AddRef();
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
