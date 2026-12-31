// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include <math.h>
#include "cGZWinF2.h"
#include "cIGZDrawContext.h"

class cIGZWinSlider;

// (the service at 0x00913C72 under a name of its own: slot 17 creates a window by class id)
class cIGZWinFactoryF : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual cIGZWinScrollbar *CreateWin(uint32_t clsid, uint32_t flags, uint32_t a, uint32_t b, uint32_t c) = 0;   // slot 17
};
cIGZWinFactoryF *RZGetWinFactoryF();   // 0x00913C72

// ---- the grid window's surface (slots as used by the paint code)
template <int K, int N> struct FIdx {};
template <class B, int K, int N> struct FPad : FPad<B, K, N - 1> { virtual void fp(FIdx<K, N>) = 0; };
template <class B, int K> struct FPad<B, K, 0> : B {};
struct cF2Pad0 : cIGZUnknown {};
struct cF2SurfA : FPad<cF2Pad0, 1, 3> { virtual bool Lock(uint32_t f) = 0; virtual void Unlock(uint32_t f) = 0; };
struct cF2SurfB : FPad<cF2SurfA, 2, 4> { virtual const cRZRect *GetRect() = 0; };
struct cF2SurfC : FPad<cF2SurfB, 3, 7> { virtual void FillRect(uint32_t color, const cRZRect *r, uint32_t f) = 0; };
typedef cF2SurfC cF2Surf;

#pragma code_seg(".text$009D37C6")
bool cGZWinF2::GZPaint()
{
	if (dirty)
		Layout354F();
	if (GetFlagF(0x20))
	{
		member6C->SetColor(int124);
		member6C->Fill(rect24);
	}
	if (limit160 > 0)
	{
		if (b11E)
		{
			PruneSelection();
			b11E = false;
		}
		if (GetFlagF(0x20))
		{
			if (((cF2Surf *)surf)->Lock(0x8001))
			{
				const cRZRect *r = ((cF2Surf *)surf)->GetRect();
				cRZRect lr;
				lr.left = r->left;
				lr.top = r->top;
				lr.right = r->right;
				lr.bottom = r->bottom;
				((cF2Surf *)surf)->FillRect(int124, &lr, 0);
				((cF2Surf *)surf)->Unlock(0x8001);
			}
		}
		uint32_t count = 0;
		std::vector<bool> bits;
		DrawItem(root, &count, 0, &bits, 0);
		cRZRect rr = rect184;
		rr.Offset(f140, 0);
		member6C->Blt(surf, rr, rect194);
	}
	return true;
}

#pragma code_seg(".text$009D2485")
bool cGZWinF2::GetChildIds(int32_t id, int32_t *out)
{
	if (out)
	{
		cItemF2 *item = FindItem(id);
		if (item)
		{
			std::list<cItemF2 *> &k = item->kids;
			std::list<cItemF2 *>::iterator end = k.end();
			std::list<cItemF2 *>::iterator it = k.begin();
			if (it != end)
			{
				int32_t *p = out;
				do
				{
					*p = (*it)->id;
					++it;
					p++;
				} while (it != end);
			}
			return true;
		}
	}
	return false;
}


#pragma code_seg(".text$009D3E03")
bool cGZWinF2::Slot46(int32_t id)
{
	cItemF2 *item = FindItem(id);
	if (item)
	{
		if (dirty)
			Layout354F();
		if (item->b47)
		{
			uint32_t pos = item->f7C;
			if (pos >= pos158 && pos < base168 + pos158)
				return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009D407E")
void cGZWinF2::ClearExtraObjs()
{
	std::vector<cRecF2> &v = recs;
	uint32_t n = v.size();
	if (n > 4)
	{
		for (uint32_t i = 4; i < n; i++)
			if (v[i].obj)
				v[i].obj->Release();
		v.resize(4);
	}
}
#pragma code_seg()
