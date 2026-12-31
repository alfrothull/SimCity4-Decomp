// flags: o1
#include "cRZTimer.h"
// NM 009BCBC5 cGZWinTextEdit::AvailW: orig 73 B, ours 75 B, 21 diff lines; width minus gutters and vertical scrollbar
// NM 009BCC0E cTEOuter::AvailH: orig 73 B, ours 75 B, 21 diff lines; height minus gutters and horizontal scrollbar
// NM 009BCE3D cGZWinTextEdit::PlaceScrollbars: orig 454 B, ours 409 B, 33 diff lines; sets areas of the two scrollbars
// NM 009BD278 cTEI::SetImageA: orig 129 B, ours 135 B, 38 diff lines; addref/release image, copy rect, show in scrollbar
// NM 009BD2F9 cTEI::SetImageB: orig 129 B, ours 135 B, 38 diff lines; same for the second image
// NM 009BD610 cTEI2::OffsetIndex: orig 94 B, ours 84 B, 35 diff lines; line start plus offset, clamped to text size
// NM 009BD89D cTEI2::MoveWords: orig 250 B, ours 263 B, 38 diff lines; word stepping with the char-class helper 0x9BC5CC
// NM 009BDB00 cTEOuter::MaxLineWidth: orig 131 B, ours 132 B, 32 diff lines; widest line over all or the visible lines
// NM 009BDB83 cTEOuter::FitLine: orig 334 B, ours 358 B, 23 diff lines; char stepping until the width is reached (control flow approximate)
// NM 009BDFC7 cTEI2::ScrollHome: orig 66 B, ours 68 B, 24 diff lines; reset scroll offsets
// NM 009BE111 cTEI2::FitHeight: orig 104 B, ours 102 B, 29 diff lines; resize to a whole number of rows
// NM 009BE179 cTEI2::GetColAt: orig 192 B, ours 188 B, 19 diff lines; column for an x position
// NM 009BE239 cTEI2::GetPointAt: orig 162 B, ours 166 B, 27 diff lines; x/y for a line and column
// NM 009BE302 cGZWinTextEdit::ScrollCaretIntoView: orig 373 B, ours 383 B, 20 diff lines; vertical and horizontal scroll fixups (flag 0x200 branch approximate)
// NM 009BE477 cGZWinTextEdit::CreateScrollbars: orig 413 B, ours 387 B, 26 diff lines; creates the scrollbar windows on demand
// NM 009BE614 cGZWinTextEdit::FilterString: orig 186 B, ours 180 B, 26 diff lines; erases rejected chars from a string (helper calls guessed)
// NM 009BE6CE cGZWinTextEdit::SelectWord: orig 225 B, ours 196 B, 30 diff lines; extends selection by the char-class helper
// NM 009BE7AF cGZWinTextEdit::UpdateScrollbarVisibility: orig 179 B, ours 178 B, 26 diff lines; create or release scrollbars by size
// NM 009BE862 cGZWinTextEdit::GZOnMouseDownL: orig 227 B, ours 227 B, 6 diff lines; places caret, double click selects word
// NM 009BE96A cTEI2::Find: orig 53 B, ours 53 B, 7 diff lines; string find (case flag) returning -1 when absent
#define AT(t, p, o) (*(t *)((char *)(p) + (o)))

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};
template <int O, class R> struct VT0 : Fill<O / 4> { virtual R s() = 0; };
template <int O, class R, class A> struct VT1 : Fill<O / 4> { virtual R s(A) = 0; };
template <int O, class R, class A, class B> struct VT2 : Fill<O / 4> { virtual R s(A, B) = 0; };
template <int O, class R, class A, class B, class C> struct VT3 : Fill<O / 4> { virtual R s(A, B, C) = 0; };
template <int O, class R, class A, class B, class C, class D> struct VT4 : Fill<O / 4> { virtual R s(A, B, C, D) = 0; };
template <int O, class R, class A, class B, class C, class D, class E> struct VT5 : Fill<O / 4> { virtual R s(A, B, C, D, E) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F> struct VT6 : Fill<O / 4> { virtual R s(A, B, C, D, E, F) = 0; };
template <int O, class R> __forceinline R vcall(void *o) { return ((VT0<O, R> *)o)->s(); }
template <int O, class R, class A> __forceinline R vcall(void *o, A a) { return ((VT1<O, R, A> *)o)->s(a); }
template <int O, class R, class A, class B> __forceinline R vcall(void *o, A a, B b) { return ((VT2<O, R, A, B> *)o)->s(a, b); }
template <int O, class R, class A, class B, class C> __forceinline R vcall(void *o, A a, B b, C c) { return ((VT3<O, R, A, B, C> *)o)->s(a, b, c); }
template <int O, class R, class A, class B, class C, class D> __forceinline R vcall(void *o, A a, B b, C c, D d) { return ((VT4<O, R, A, B, C, D> *)o)->s(a, b, c, d); }
template <int O, class R, class A, class B, class C, class D, class E> __forceinline R vcall(void *o, A a, B b, C c, D d, E e) { return ((VT5<O, R, A, B, C, D, E> *)o)->s(a, b, c, d, e); }
template <int O, class R, class A, class B, class C, class D, class E, class F> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f) { return ((VT6<O, R, A, B, C, D, E, F> *)o)->s(a, b, c, d, e, f); }
template <int O, class R, class A, class B, class C, class D, class E, class F, class G> struct VT7 : Fill<O / 4> { virtual R s(A, B, C, D, E, F, G) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H> struct VT8 : Fill<O / 4> { virtual R s(A, B, C, D, E, F, G, H) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I> struct VT9 : Fill<O / 4> { virtual R s(A, B, C, D, E, F, G, H, I) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F, class G> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f, G g) { return ((VT7<O, R, A, B, C, D, E, F, G> *)o)->s(a, b, c, d, e, f, g); }
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f, G g, H h) { return ((VT8<O, R, A, B, C, D, E, F, G, H> *)o)->s(a, b, c, d, e, f, g, h); }
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f, G g, H h, I i) { return ((VT9<O, R, A, B, C, D, E, F, G, H, I> *)o)->s(a, b, c, d, e, f, g, h, i); }
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I, class J> struct VT10 : Fill<O / 4> { virtual R s(A, B, C, D, E, F, G, H, I, J) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I, class J, class K> struct VT11 : Fill<O / 4> { virtual R s(A, B, C, D, E, F, G, H, I, J, K) = 0; };
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I, class J> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f, G g, H h, I i, J j) { return ((VT10<O, R, A, B, C, D, E, F, G, H, I, J> *)o)->s(a, b, c, d, e, f, g, h, i, j); }
template <int O, class R, class A, class B, class C, class D, class E, class F, class G, class H, class I, class J, class K> __forceinline R vcall(void *o, A a, B b, C c, D d, E e, F f, G g, H h, I i, J j, K k) { return ((VT11<O, R, A, B, C, D, E, F, G, H, I, J, K> *)o)->s(a, b, c, d, e, f, g, h, i, j, k); }

#include <vector>
struct TE;
struct TE
{ char pad_0x0[0x4c]; int f_0x4c; char pad_0x50[0xcc]; unsigned f_0x11c; unsigned f_0x120; unsigned f_0x124; unsigned f_0x128; char pad_0x12c[0x44]; int f_0x170; char pad_0x174[0xac]; unsigned f_0x220; 
	unsigned AvailW();
	unsigned AvailH();
	void PlaceScrollbars();
	bool SetImageA(void *img, const int *r);
	bool SetImageB(void *img, const int *r);
	unsigned MaxLineWidth(bool all);
	void FitLine(unsigned line, unsigned maxw, unsigned *outPos, unsigned *outEnd, unsigned *outOver);
	void ScrollCaretIntoView();
	bool CreateScrollbars(bool v, bool h);
	unsigned FilterString(void *dst, void *src, int pos);
	bool SelectWord();
	bool UpdateScrollbarVisibility();
	bool GZOnMouseDownL(int x, int z, unsigned flags);
	void EnsureLine();
	void UpdateScrollbars(bool full);   // 0x009BDCD1
	unsigned GetScrollX();   // 0x009BDDC2
	void ClampSel();   // 0x009BDA65
	void Fn9BF98B();   // 0x009BF98B
	bool ReleaseScrollbars(bool a, bool b);   // 0x009BCDBA
	void TrimTrailingNewline();   // 0x009BD0AF
	void CaptureMouse();   // 0x0099BDFE
};



















#pragma code_seg(".text$009BE862")
bool TE::GZOnMouseDownL(int x, int z, unsigned flags)
{
	if (f_0x128 & 1)
	{
		bool dbl = false;
		cRZTimer *t = (cRZTimer *)((char *)this + 0x208);
		if (t->IsTimerRunning())
		{
			if (t->GetElapsedTime() < f_0x220)
			{
				dbl = true;
				t->Reset();
			}
			else
				t->Restart();
		}
		else
			t->Restart();
		CaptureMouse();
		int a, b;
		vcall<0xec, void>((char *)this + 0xd8, &a, &b, x, z);
		vcall<0x110, void>((char *)this + 0xd8, a, b);
		TrimTrailingNewline();
		f_0x124 = f_0x11c;
		if (!(flags & 1))
			f_0x120 = f_0x11c;
		if (dbl)
			SelectWord();
		vcall<0x170, void>(this);
		f_0x170 = -1;
	}
	else
		vcall<0x240, void>(this, f_0x4c, 0x9b1552d6, (char *)this + 0xd8, x, z);
	return true;
}




#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/o1/cGZWinTextEdit/D39_TEMouseDown.cpp
