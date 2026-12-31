// flags: o1
// MATCH 00936135: orig 65 B, ours 65 B; byte-identical
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cIGZString.h"
#include "models/RZSysServPtr.h"

class cIGZSvcBB1BD9A8
{
public:
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void Shutdown();
	virtual void v5();
	virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
	virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
	virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
	virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
	virtual void v42(); virtual void v43();
	virtual void GetResource(int id, uint32_t iid, void **out);   // 44 (0xb0)
};

struct IFwObjD5 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void Notify(); };
struct cFwPtrD5r
{
	IFwObjD5 *p;
	cFwPtrD5r &Init();   // 0x00936176
	~cFwPtrD5r();        // 0x0093619B
};
struct cDirectorD5 { bool PreAppShutdown(); };

#pragma code_seg(".text$00936135")
bool cDirectorD5::PreAppShutdown()
{
	cRZSysServPtrGame<cIGZSvcBB1BD9A8, 0xBB1BD9A8, 0x1B2CE671> svc;
	if (svc)
		svc->Shutdown();
	cFwPtrD5r fw;
	fw.Init();
	if (fw.p)
		fw.p->Notify();
	return true;
}
#pragma code_seg()
