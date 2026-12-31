#pragma once

// Smart pointer that releases a GZCOM interface when it goes out of scope. The name is the original one (names/mac64_pairs.tsv).
// Out of line copies: constructor from a pointer 0x004F20C0, copy constructor 0x00966956. The assignment from a pointer copies
// the old pointer after its test: inlined at 0x0054956A and 0x0078E4C2 it is tested, copied and tested again.
// The copy assignment is there in two forms. The out of line one, 0x0054DB10, tests this != &other first, and so do the expansions in
// 0x005D43F0, 0x005DDEC0 and 0x0052A650; these sources keep a class of their own. 0x0056F800 and 0x0043FF60 match only without that test, as
// it is written here. Most other sources give the same bytes with both.
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	cRZAutoRefCount(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	cRZAutoRefCount(const cRZAutoRefCount &other) : p(other.p)
	{
		if (p)
			p->AddRef();
	}
	~cRZAutoRefCount()
	{
		if (p)
			p->Release();
	}
	cRZAutoRefCount &operator=(T *q)
	{
		if (q != p)
		{
			T *old = p;
			if (q)
				q->AddRef();
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	cRZAutoRefCount &operator=(const cRZAutoRefCount &other) { return *this = other.p; }
	T *operator->() const { return p; }
	T &operator*() const { return *p; }
	operator T *() const { return p; }
	// for QueryInterface(): releases the current object first
	void **AsPPVoid()
	{
		if (p)
		{
			T *old = p;
			p = 0;
			old->Release();
		}
		return (void **)&p;
	}

	T **AsPPObj() { return &p; }

	T *p;
};
