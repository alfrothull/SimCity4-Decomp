// flags: o1
// cGZWinF2 (grid/tree window, class name from dec/f53_winf.cpp): stand-in with
// only the members the functions here touch.
#include <stddef.h>
#include <map>
#include "cGZWinF2.h"

typedef int int32_t;
typedef unsigned int uint32_t;

#pragma code_seg(".text$009D3312")
void cGZWinF2::EnsureRoot()
{
	if (root == 0)
	{
		cItemF2 *n = new cItemF2();
		n->id = 0;
		n->b44 = true;
		n->b45 = true;
		n->b46 = false;
		n->parent = 0;
		n->f1C = 0;
		n->b4B = false;
		n->f3C = 2;
		n->f40 = 3;
		n->f34 = 0;
		n->f38 = 1;
		n->obj = defObj;
		n->f24 = f174;
		n->f28 = f17C;
		n->f2C = f178;
		n->f30 = int180;
		int32_t key = f0DC++;
		root = n;
		items[key] = n;
	}
}
#pragma code_seg()
