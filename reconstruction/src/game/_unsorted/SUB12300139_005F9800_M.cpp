// Builds a standard message with four values and an object and hands it to the message server,
// queued (post) or at once.
#include <stddef.h>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZMessage2Standard.h"
#include "cIGZMessageServer2.h"

class cRZMessage2Standard_005F9800 : public cIGZMessage2Standard
{
public:
	virtual bool Create(uint32_t dwTypeIID, void **ppUnknown) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t dwType);
	virtual bool operator==(const cIGZMessage2 &msgOther) const;
	virtual bool operator<(const cIGZMessage2 &msgOther) const;
	virtual bool GetHasData1() const;
	virtual void *GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1(void *ulData);
	virtual void SetVoid1(void *pData);
	virtual bool GetHasData2() const;
	virtual void *GetData2() const;
	virtual void *GetVoid2() const;
	virtual void SetData2(void *ulData);
	virtual void SetVoid2(void *pData);
	virtual bool GetHasData3() const;
	virtual void *GetData3() const;
	virtual void *GetVoid3() const;
	virtual void SetData3(void *ulData);
	virtual void SetVoid3(void *pData);
	virtual bool GetHasData4() const;
	virtual void *GetData4() const;
	virtual void *GetVoid4() const;
	virtual void SetData4(void *ulData);
	virtual void SetVoid4(void *pData);
	virtual bool GetHasString() const;
	virtual bool GetString(uint32_t dwMaxLen, void **ppStringOut) const;
	virtual void SetString(cIGZString *pString);
	virtual bool GetHasIGZUnknown() const;
	virtual cIGZUnknown *GetIGZUnknown() const;
	virtual void SetIGZUnknown(cIGZUnknown *pObj);
	virtual bool GetHasExtra() const;
	virtual bool GetExtra(uint32_t dwLen, void **ppOut) const;
	virtual void SetExtra(cIGZSerializable *pSerializable);
	cRZMessage2Standard_005F9800();              // 0x009134D6
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	static void *operator new(size_t size);      // 0x009133DA

private:
	char pad_0x04[0x28];
};

extern cIGZMessageServer2 *gMessageServer_005F9800;    // 0x00B43CCC

#pragma code_seg(".text$005F9800")
bool SC4BroadcastMessage2Inl(bool post, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3, uint32_t data4, cIGZUnknown *object)
{
	cIGZMessageServer2 *server = gMessageServer_005F9800;
	if (server)
	{
		cRZAutoRefCount<cIGZMessage2Standard> message(new cRZMessage2Standard_005F9800);
		message->SetType(type);
		message->SetData1(reinterpret_cast<void *>(data1));
		message->SetData2(reinterpret_cast<void *>(data2));
		message->SetData3(reinterpret_cast<void *>(data3));
		message->SetData4(reinterpret_cast<void *>(data4));
		message->SetIGZUnknown(object);
		if (post)
			server->MessagePost(message, 0);
		else
			server->MessageSend(message);
		message = 0;   // the same early release as in 0x00791D70
		return true;
	}
	return false;
}
#pragma code_seg()
