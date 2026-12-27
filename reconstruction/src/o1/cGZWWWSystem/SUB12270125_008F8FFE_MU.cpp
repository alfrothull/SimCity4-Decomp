// flags: o1
// cGZWWWSystem_008F8FFE::LoadHTTPDocument (class tables): serves an HTTP request from the
// cache when allowed (the data in RAM, or the cached file's path), joins an
// identical pending request, or starts a new request on the HTTP client
// (with the cookie header when cookies are on). Returns the job id or 0.
#include <list>
#include <string>
#include "gzcom.h"
#include "cIGZString.h"
class cRZString : public cIGZString, public std::string
{
public:
	cRZString();
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

	void MakeLower();

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};

class cRZCriticalSection
{
public:
	virtual ~cRZCriticalSection();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
private:
	void *platformData;
};

// a job record (lists at +0x40/+0x44; names inferred)
struct sElem_008F8FFE
{
	sElem_008F8FFE();    // 0x008F7284
	sElem_008F8FFE(const sElem_008F8FFE &o);
	~sElem_008F8FFE();   // 0x008F729B
	sElem_008F8FFE &operator=(const sElem_008F8FFE &o);
	uint32_t id;
	uint32_t kind;
	cRZString url;
	int i1c, time, i24, preference;
	bool fromDisk;
	std::string data;
	int requestID, i40;
	void *client;
	cIGZUnknown *target;
	void *userData;
};

// an HTTP header (name, value)
struct sHttpHeader_008F8FFE
{
	std::string name, value;
	sHttpHeader_008F8FFE();    // 0x008F7195
	~sHttpHeader_008F8FFE();   // 0x008181E0
};

class cRZURL_008F8FFE
{
public:
	cRZString &GetURL();   // 0x008216C0
};

struct sCacheBuf_008F8FFE
{
	char *data;
	unsigned size;
	unsigned short refs;
	unsigned Release();   // 0x008FC3C3
};

class cIGZWWWCache_008F8FFE   // TODO(layout): only the slots used here
{
public:
	virtual void vfn_0x0_008F8FFE(); virtual void vfn_0x4_008F8FFE(); virtual void vfn_0x8_008F8FFE(); virtual void vfn_0xc_008F8FFE();
	virtual void vfn_0x10_008F8FFE(); virtual void vfn_0x14_008F8FFE(); virtual void vfn_0x18_008F8FFE(); virtual void vfn_0x1c_008F8FFE();
	virtual void vfn_0x20_008F8FFE(); virtual void vfn_0x24_008F8FFE(); virtual void vfn_0x28_008F8FFE(); virtual void vfn_0x2c_008F8FFE();
	virtual bool Contains(const cRZString &url);                         // +0x30
	virtual void vfn_0x34_008F8FFE(); virtual void vfn_0x38_008F8FFE();
	virtual bool ReadData(const cRZString &url, sCacheBuf_008F8FFE **data);       // +0x3c
	virtual bool GetFilePath(const cRZString &url, cRZString &path);     // +0x40
	virtual void vfn_0x44_008F8FFE(); virtual void vfn_0x48_008F8FFE(); virtual void vfn_0x4c_008F8FFE();
	virtual uint32_t GetDataSize(const cRZString &url);                  // +0x50
};

class cIGZCookieJar_008F8FFE   // TODO(layout)
{
public:
	virtual void vfn_0x0_008F8FFE(); virtual void vfn_0x4_008F8FFE(); virtual void vfn_0x8_008F8FFE(); virtual void vfn_0xc_008F8FFE();
	virtual void vfn_0x10_008F8FFE(); virtual void vfn_0x14_008F8FFE(); virtual void vfn_0x18_008F8FFE(); virtual void vfn_0x1c_008F8FFE();
	virtual void vfn_0x20_008F8FFE(); virtual void vfn_0x24_008F8FFE(); virtual void vfn_0x28_008F8FFE(); virtual void vfn_0x2c_008F8FFE();
	virtual bool GetCookies(const cRZString &url, std::string &cookies); // +0x30
};

class cRZHTTPClient_008F8FFE
{
public:
	int SetBusy(bool busy);   // 0x00817A70
	int Request(int type, const cRZString &url, void *source, bool flag, sHttpHeader_008F8FFE *headers, unsigned headerCount, int extra);   // 0x0081CDA0
};

void RZCopyToStd_008F8FFE(const cRZString *src, std::string *dst);   // 0x0090F31B
extern "C" long __cdecl time(long *t);

class cGZWWWSystem_008F8FFE
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(void *msg);
	virtual int LoadFileDocument_008F8FFE(void *, void *, int, void *);
	virtual int LoadHTTPDocument(cRZURL_008F8FFE &url, cIGZUnknown *target, int preference, void *userData, bool allowCache);
	virtual int LoadFTPDocument_008F8FFE(void *, void *, int, void *);
	virtual void vfn_0x1c_008F8FFE(); virtual void vfn_0x20_008F8FFE(); virtual void vfn_0x24_008F8FFE(); virtual void vfn_0x28_008F8FFE();
	virtual void vfn_0x2c_008F8FFE(); virtual void vfn_0x30_008F8FFE(); virtual void vfn_0x34_008F8FFE(); virtual void vfn_0x38_008F8FFE();
	virtual void SendJobResultNotification_008F8FFE(cIGZUnknown *target, sElem_008F8FFE *job);   // +0x3c

	char pad_0x4[0x2c - 4];   // TODO(layout): the other interfaces
	int jobCount;                       // +0x2c
	cRZCriticalSection lock;            // +0x30
	char pad_0x38[0x40 - 0x38];
	std::list<sElem_008F8FFE> pendingJobs;       // +0x40
	std::list<sElem_008F8FFE> waitingJobs;       // +0x44
	bool cookiesEnabled;                // +0x48
	bool cacheEnabled;                  // +0x49
	cIGZWWWCache_008F8FFE *cache;                // +0x4c
	cRZHTTPClient_008F8FFE *httpClient;          // +0x50
	void *ftpClient;                    // +0x54
	cIGZCookieJar_008F8FFE *cookieJar;           // +0x58
};

#pragma code_seg(".text$008F8FFE")
int cGZWWWSystem_008F8FFE::LoadHTTPDocument(cRZURL_008F8FFE &url, cIGZUnknown *target, int preference, void *userData, bool allowCache)
{
	int result = 0;
	long now = time(0);
	if (target)
	{
		cRZString urlText_008F8FFE(url.GetURL());
		sElem_008F8FFE job;
		lock.Lock();
		if (cacheEnabled && allowCache && cache->Contains(urlText_008F8FFE))
		{
			sElem_008F8FFE cached;
			bool found = false;
			uint32_t size = cache->GetDataSize(urlText_008F8FFE);
			sCacheBuf_008F8FFE *buffer;
			if (preference <= 2 && (size < 500000 || (preference == 1 && size < 2000000) || preference == 0) &&
			    cache->ReadData(urlText_008F8FFE, &buffer))
			{
				cached.data.assign(buffer->data, buffer->size);
				buffer->Release();
				cached.fromDisk = false;
				found = true;
			}
			else
			{
				cRZString path;
				if (cache->GetFilePath(urlText_008F8FFE, path))
				{
					RZCopyToStd_008F8FFE(&path, &cached.data);
					cached.fromDisk = true;
					found = true;
				}
			}
			if (found)
			{
				cached.id = ++jobCount;
				cached.kind = 1;
				cached.url = urlText_008F8FFE;
				cached.time = now;
				cached.preference = preference;
				cached.target = target;
				cached.userData = userData;
				cached.i1c = 1;
				cached.i24 = 100;
				cached.requestID = 0;
				cached.i40 = 0;
				cached.client = 0;
				lock.Unlock();
				SendJobResultNotification_008F8FFE(target, &cached);
				target->Release();
				return cached.id;
			}
		}

		for (std::list<sElem_008F8FFE>::iterator it = pendingJobs.begin(); it != pendingJobs.end(); ++it)
		{
			sElem_008F8FFE &pending = *it;
			if (pending.url == urlText_008F8FFE)
			{
				job.id = ++jobCount;
				job.kind = 1;
				job.url = urlText_008F8FFE;
				job.time = now;
				job.preference = preference;
				job.client = httpClient;
				job.target = target;
				job.userData = userData;
				job.i1c = 0;
				job.i24 = 0;
				job.fromDisk = false;
				job.requestID = 0;
				job.i40 = 0;
				waitingJobs.push_back(job);
				lock.Unlock();
				return job.id;
			}
		}
		lock.Unlock();

		sHttpHeader_008F8FFE *headers = 0;
		unsigned headerCount = 0;
		if (cookiesEnabled)
		{
			std::string cookies;
			if (cookieJar->GetCookies(urlText_008F8FFE, cookies))
			{
				headerCount = 1;
				headers = new sHttpHeader_008F8FFE[1];
				headers->name = "Cookie";
				headers->value = cookies;
			}
		}
		httpClient->SetBusy(true);
		result = httpClient->Request(2, urlText_008F8FFE, 0, false, headers, headerCount, 0);
		if (result)
		{
			job.kind = 1;
			job.url = urlText_008F8FFE;
			job.time = now;
			job.preference = preference;
			job.requestID = result;
			job.client = httpClient;
			job.target = target;
			job.userData = userData;
			job.i1c = 0;
			job.i24 = 0;
			job.fromDisk = false;
			job.i40 = 0;
			lock.Lock();
			job.id = ++jobCount;
			result = job.id;
			pendingJobs.push_back(job);
			lock.Unlock();
		}
		httpClient->SetBusy(false);
		if (headers)
			delete[] headers;
	}
	return result;
}
#pragma code_seg()


// submitted: noratheexplora; model Claude Opus 5.6
