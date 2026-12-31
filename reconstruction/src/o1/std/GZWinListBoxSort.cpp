// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include <vector>
#include "cGZWinListBox.h"
#include "cIGZWinMgr.h"

#pragma warning(disable: 4716)

class cIObjCmp70
{
public:
	virtual void S0() = 0; virtual void S1() = 0; virtual void S2() = 0; virtual void S3() = 0;
	virtual void S4() = 0; virtual void S5() = 0; virtual void S6() = 0; virtual void S7() = 0;
	virtual void S8() = 0; virtual void S9() = 0; virtual void S10() = 0; virtual void S11() = 0;
	virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0;
	virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0;
	virtual int32_t Compare(const cLBItem &a, const cLBItem &b, bool cs) = 0;   // slot 22
};
class cISvc70
{
public:
	virtual void S0() = 0; virtual void S1() = 0; virtual void S2() = 0; virtual void S3() = 0;
	virtual void S4() = 0; virtual void S5() = 0; virtual void S6() = 0; virtual void S7() = 0;
	virtual void S8() = 0; virtual void S9() = 0; virtual void S10() = 0; virtual void S11() = 0;
	virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0;
	virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
	virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
	virtual void S28() = 0; virtual void S29() = 0; virtual void S30() = 0; virtual void S31() = 0;
	virtual void S32() = 0; virtual void S33() = 0; virtual void S34() = 0; virtual void S35() = 0;
	virtual void S36() = 0; virtual void S37() = 0;
	virtual cIObjCmp70 *GetObj(int32_t n) = 0;   // slot 38
};
cISvc70 *RZGetService913D7A70();   // 0x00913D7A

struct cLBCmp70
{
	cIObjCmp70 *p;
	bool operator()(const cLBItem &a, const cLBItem &b) const { return p->Compare(a, b, true) < 0; }
};

#pragma code_seg(".text$009CB16A")
bool cGZWinListBox::Slot16()
{
	cRZString buf;
	int32_t idx;
	cIObjCmp70 *cmp = RZGetService913D7A70()->GetObj(0);
	if (unkF8 >= 0)
		Ext3(unkF8, buf);
	std::list<cLBItem> &items = *reinterpret_cast<std::list<cLBItem> *>(&member);
	std::vector<cLBItem> v(unk164);
	std::copy(items.begin(), items.end(), v.begin());
	cLBCmp70 c;
	c.p = cmp;
	std::sort(v.begin(), v.end(), c);
	std::list<cLBItem>::iterator r = std::copy(v.begin(), v.end(), items.begin());
	if (unkF8 != -1)
	{

		Ext4(&idx, (const cLBItem *)&buf);
		SelectItem(idx, true);
	}
}


class cISvc913C72f70 : public cIGZUnknown
{
public:
	virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06(); virtual void U07();
	virtual void U08(); virtual void U09(); virtual void U10(); virtual void U11(); virtual void U12();
	virtual void U13(); virtual void U14(); virtual void U15(); virtual void U16(); virtual void U17();
	virtual void U18(); virtual void U19(); virtual void U20(); virtual void U21(); virtual void U22();
	virtual void U23(); virtual void U24(); virtual void U25(); virtual void U26(); virtual void U27();
	virtual void U28(); virtual void U29(); virtual void U30(); virtual void U31(); virtual void U32();
	virtual void U33(); virtual void U34(); virtual void U35(); virtual void U36(); virtual void U37();
	virtual void U38(); virtual void U39();
	virtual uint32_t GetThreshold();   // slot 40
};
cISvc913C72f70 *RZGetSvc913C72f70();   // 0x00913C72

#pragma code_seg(".text$009C94AD")
bool cGZWinListBox::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
    int32_t idx = Slot34(x, z, true);
    if (IsMouseCaptured())
    {
        if (!IsPointInWindowWindowCoordinates(x, z))
        {
            Ext15(-1);
            return true;
        }
        cIGZAsWinObj *child = Child92AE();
        if (child)
        {
            int32_t cx = x, cz = z;
            cIGZWin *win = child->AsIGZWin();
            WindowToWindowCoordinates(win, cx, cz);
            if (cx >= 0 && cz >= 0 && cx < win->GetW() && cz < win->GetH())
            {
                cGZMessage m;
                m.type = 7;
                m.data1 = cx;
                m.data2 = cz;
                m.data3 = flags;
                bool r = win->DoMessage(m);
                b161 = RZGetWinMgr()->GZGetCapture() == win;
                CaptureMouse();
                return r;
            }
        }
        Ext15(idx);
        return true;
    }
    CaptureMouse();
    if (!(idx >= GetCount() || idx == Slot12()))
        SelectItem(idx, true);
    if (unk120 == idx)
    {
        if (timer->GetElapsedTime() < RZGetSvc913C72f70()->GetThreshold())
            b11C = true;
    }
    else
        unk120 = idx;
    timer->Restart();
    return true;
}


template class std::vector<cLBItem>;
template class std::list<cLBItem>;
#pragma code_seg()
// @place 009C8F4C ??RcLBCmp70@@QBE_NABUcLBItem@@0@Z
// @place 009CA172 ??$__uninitialized_fill_n@PAUcLBItem@@IU1@@_STL@@YAPAUcLBItem@@PAU1@IABU1@ABU__false_type@0@@Z
// @place 009CA851 ??$__copy_backward@PAUcLBItem@@PAU1@H@_STL@@YAPAUcLBItem@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z
// @place 009C9314 ??$__median@UcLBItem@@UcLBCmp70@@@_STL@@YAABUcLBItem@@ABU1@00UcLBCmp70@@@Z
// @place 009C9DF6 ??0?$_Vector_base@UcLBItem@@V?$allocator@UcLBItem@@@_STL@@@_STL@@QAE@IABV?$allocator@UcLBItem@@@1@@Z
// @place 009CAB02 ??$__copy@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@_STL@@PAUcLBItem@@H@_STL@@YAPAUcLBItem@@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@0@0PAU1@ABUinput_iterator_tag@0@PAH@Z
// @place 009CAB28 ??$__copy@PAUcLBItem@@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@_STL@@H@_STL@@YA?AU?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@0@PAUcLBItem@@0U10@ABUrandom_access_iterator_tag@0@PAH@Z
// @place 009CACD6 ??$__copy_aux@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@_STL@@PAUcLBItem@@@_STL@@YAPAUcLBItem@@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@0@0PAU1@ABU__false_type@0@@Z
// @place 009CACFC ??$__copy_aux@PAUcLBItem@@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@_STL@@@_STL@@YA?AU?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@0@PAUcLBItem@@0U10@ABU__false_type@0@@Z
// @place 009CA6FB ??1?$vector@UcLBItem@@V?$allocator@UcLBItem@@@_STL@@@_STL@@QAE@XZ
// @place 009CA6FB ?_M_clear@?$vector@UcLBItem@@V?$allocator@UcLBItem@@@_STL@@@_STL@@IAEXXZ
// @place 009CAE62 ??$copy@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@_STL@@PAUcLBItem@@@_STL@@YAPAUcLBItem@@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@0@0PAU1@@Z
// @place 009CAE86 ??$copy@PAUcLBItem@@U?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@_STL@@@_STL@@YA?AU?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@0@PAUcLBItem@@0U10@@Z
// @place 009CA788 ??$__unguarded_linear_insert@PAUcLBItem@@U1@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@U1@UcLBCmp70@@@Z
// @place 009CA7D6 ??$__push_heap@PAUcLBItem@@HU1@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@HHU1@UcLBCmp70@@@Z
// @place 009CAEF6 ??$__linear_insert@PAUcLBItem@@U1@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@0U1@UcLBCmp70@@@Z
// @place 009CAB5F ??$__unguarded_insertion_sort_aux@PAUcLBItem@@U1@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@00UcLBCmp70@@@Z
// @place 009CAD23 ??$__unguarded_partition@PAUcLBItem@@U1@UcLBCmp70@@@_STL@@YAPAUcLBItem@@PAU1@0U1@UcLBCmp70@@@Z
// @place 009CAFA2 ??$__insertion_sort@PAUcLBItem@@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@0UcLBCmp70@@@Z
// @place 009CADE4 ??$__make_heap@PAUcLBItem@@UcLBCmp70@@U1@H@_STL@@YAXPAUcLBItem@@0UcLBCmp70@@0PAH@Z
// @place 009CAE39 ??$__pop_heap_aux@PAUcLBItem@@U1@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@00UcLBCmp70@@@Z
// @place 009CB03B ??$__final_insertion_sort@PAUcLBItem@@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@0UcLBCmp70@@@Z
// @place 009CAEAB ??$make_heap@PAUcLBItem@@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@0UcLBCmp70@@@Z
// @place 009CAF61 ??$sort_heap@PAUcLBItem@@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@0UcLBCmp70@@@Z
// @place 009CAFD8 ??$__partial_sort@PAUcLBItem@@U1@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@000UcLBCmp70@@@Z
// @place 009CB082 ??$partial_sort@PAUcLBItem@@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@00UcLBCmp70@@@Z
// @place 009CB09D ??$__introsort_loop@PAUcLBItem@@U1@HUcLBCmp70@@@_STL@@YAXPAUcLBItem@@00HUcLBCmp70@@@Z
// @place 009CB124 ??$sort@PAUcLBItem@@UcLBCmp70@@@_STL@@YAXPAUcLBItem@@0UcLBCmp70@@@Z
// @place 009CA01B ?erase@?$list@UcLBItem@@V?$allocator@UcLBItem@@@_STL@@@_STL@@QAE?AU?$_List_iterator@UcLBItem@@U?$_Nonconst_traits@UcLBItem@@@_STL@@@2@U32@0@Z
// @place 009C9DDB ??0?$_List_base@UcLBItem@@V?$allocator@UcLBItem@@@_STL@@@_STL@@QAE@ABV?$allocator@UcLBItem@@@1@@Z

#pragma code_seg(".text$009CA9FA")
bool cGZWinListBox::Ext16()
{
	return Ext13();
}
#pragma code_seg(".text$009CAA02")
bool cGZWinListBox::Ext17()
{
	return Ext14();
}
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
// merge-into: src/o1/std/GZWinListBoxSort.cpp
// merge-vas: 009C94AD
