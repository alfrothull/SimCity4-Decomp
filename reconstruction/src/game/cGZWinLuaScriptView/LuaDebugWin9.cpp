typedef unsigned int uint32_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};




#include "cRZAutoRefCount.h"

struct cWinY : Fill<70> { virtual void s70() = 0; };
struct cIS5 : Fill<5> { virtual cWinY *s5() = 0; };
struct cItem
{
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
	virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
	virtual bool s9(uint32_t, int);
	char pad_0xad[0x38 - 4 - 0x1c + 0x1c - 0x1c + 0x1c];
	uint32_t f1c_dummy;
};
struct Node { Node *next, *prev; cItem data; };
struct cI30
{
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
	virtual void vfn_0x10(void *, int);
	virtual void v5(); virtual void v6();
	virtual void s7();
	virtual void v8();
	virtual void s9(int *);
};
struct Obj10
{
	cItem *fn8AFE40(uint32_t x);
	cItem *fn8AFE90();
	void fn8AFED0();
	int fn8AFF20(uint32_t x);
	void fn8AFF60();
};

#pragma code_seg(".text$008AFE40")
cItem *Obj10::fn8AFE40(uint32_t x)
{
	for (Node *n = FLD(Node *, 0x150)->next; n != FLD(Node *, 0x150); n = n->next)
	{
		cItem *p = &n->data;
		if (p->s9(x, 0))
			return p;
	}
	return 0;
}

#pragma code_seg(".text$008AFE90")
cItem *Obj10::fn8AFE90()
{
	int idx;
	FLD(cI30 *, 0x130)->s9(&idx);
	int i = 0;
	Node *h = FLD(Node *, 0x150);
	for (Node *n = h->next; n != h; n = n->next, i++)
		if (i == idx)
			return &n->data;
	return 0;
}

#pragma code_seg(".text$008AFED0")
void Obj10::fn8AFED0()
{
	FLD(cI30 *, 0x130)->s7();
	int i = 0;
	for (Node *n = FLD(Node *, 0x150)->next; n != FLD(Node *, 0x150); n = n->next)
		FLD(cI30 *, 0x130)->vfn_0x10((char *)n + 0x1c, i++);
}

#pragma code_seg(".text$008AFF20")
int Obj10::fn8AFF20(uint32_t x)
{
	Node *h = FLD(Node *, 0x150);
	int i = 0;
	for (Node *n = h->next; n != h; n = n->next, i++)
		if (n->data.s9(x, 0))
			return i;
	return -1;
}

#pragma code_seg(".text$008AFF60")
void Obj10::fn8AFF60()
{
	for (Node *n = FLD(Node *, 0x150)->next; n != FLD(Node *, 0x150); n = n->next)
		(*(cIS5 **)((char *)n + 0x44))->s5()->s70();
}
#pragma code_seg()
