#include "cFPUGuard.h"

typedef unsigned int uint32_t;
template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};
class cSL94 : public Fill<91>
{
public:
	virtual int S91(int a) = 0;
	virtual int S92(int a) = 0;
	virtual int S93(int a) = 0;
	virtual int CloneTag(int a);
};
#pragma code_seg(".text$008B8750")
int cSL94::CloneTag(int a)
{
	cFPUGuard guard;
	return S93(S91(a));
}
#pragma code_seg()
