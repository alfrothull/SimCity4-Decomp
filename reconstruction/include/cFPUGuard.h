#ifndef SC4_CFPUGUARD_H
#define SC4_CFPUGUARD_H
// Keeps the floating point unit in double precision while Lua runs: DirectX sets it to single precision. Our name.

int FPUGetPrecision();              // 0x00892A0A
void FPUSetPrecision(int precision); // 0x008929E0

struct cFPUGuard
{
	cFPUGuard() : prev(FPUGetPrecision()), changed(prev == 0)
	{
		if (changed)
			FPUSetPrecision(1);
	}
	~cFPUGuard()
	{
		if (changed)
			FPUSetPrecision(prev);
	}

	int prev;
	bool changed;
};

#endif
