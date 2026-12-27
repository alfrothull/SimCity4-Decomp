// flags: o1
// cGZWWWSystem_008F8C5A: answers the document requests that wait for a finished HTTP job (names inferred).
#include <list>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

class cRZCriticalSection
{
public:
	cRZCriticalSection();
	virtual ~cRZCriticalSection();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();

private:
	void *platformData;
};

class cRZURL_008F8C5A
{
public:
	const cRZString &ToString_008F8C5A();   // 0x008216C0
	int GetScheme_008F8C5A();               // 0x008236A0
};

class cIGZMessageTarget2_008F8C5A
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

class cRZFile
{
public:
	cRZFile(const cIGZString &path);                   // 0x00918C00
	// virtual in the game (not in this order); all calls here are direct
	~cRZFile();                                        // 0x00918C70
	bool Open(uint32_t access, uint32_t create, uint32_t share);   // 0x00919B00
	uint32_t Length();                                 // 0x009186F5
	bool Read(void *data, uint32_t size);              // 0x00918382
	bool Write(const void *data, uint32_t size);       // 0x009183AD
	bool Close();                                      // 0x009188A5

private:
	uint8_t data[0x80];
};

void RZStringToStd_008F8C5A(const cRZString *src, std::string *dst);        // 0x0090F31B
void RZStdToString_008F8C5A(const std::string &src, cRZString &dst);        // 0x0090FBE5

// what the job loaded: the data itself, or the path of the file that holds it
struct sHTTPDocument_008F8C5A
{
	char pad_0x00[0x1c];
	cRZString url;            // +0x1c
	char pad_0x30[0x34];
	bool isFile;              // +0x64, "data" is the path of a cache file
	std::string data;         // +0x68
};

struct sHTTPJob_008F8C5A
{
	int id;
	char pad_0x04[0x14];
	sHTTPDocument_008F8C5A *document;  // +0x18
};

class cIGZHTTPJobResultMessage_008F8C5A
{
public:
	virtual void vfn_0x00_008F8C5A();
	virtual void vfn_0x04_008F8C5A();
	virtual void vfn_0x08_008F8C5A();
	virtual void vfn_0x0c_008F8C5A();
	virtual void vfn_0x10_008F8C5A();
	virtual void vfn_0x14_008F8C5A();
	virtual void vfn_0x18_008F8C5A();
	virtual void vfn_0x1c_008F8C5A();
	virtual void vfn_0x20_008F8C5A();
	virtual void vfn_0x24_008F8C5A();
	virtual void vfn_0x28();
	virtual void vfn_0x2c_008F8C5A();
	virtual void vfn_0x30_008F8C5A();
	virtual void vfn_0x34_008F8C5A();
	virtual int vfn_0x38();
	virtual void vfn_0x3c_008F8C5A();
	virtual void vfn_0x40_008F8C5A();
	virtual void vfn_0x44_008F8C5A();
	virtual void vfn_0x48_008F8C5A();
	virtual void vfn_0x4c_008F8C5A();
	virtual sHTTPJob_008F8C5A *GetJob();
};

class cNetCache_008F8C5A
{
public:
	virtual void vfn_0x00_008F8C5A();
	virtual void vfn_0x04_008F8C5A();
	virtual void vfn_0x08_008F8C5A();
	virtual void vfn_0x0c_008F8C5A();
	virtual void vfn_0x10_008F8C5A();
	virtual void vfn_0x14_008F8C5A();
	virtual void vfn_0x18_008F8C5A();
	virtual void vfn_0x1c_008F8C5A();
	virtual void vfn_0x20_008F8C5A();
	virtual void vfn_0x24_008F8C5A();
	virtual void vfn_0x28();
	virtual void vfn_0x2c_008F8C5A();
	virtual void vfn_0x30_008F8C5A();
	virtual void vfn_0x34_008F8C5A();
	virtual void vfn_0x38();
	virtual void vfn_0x3c_008F8C5A();
	virtual void vfn_0x40_008F8C5A();
	virtual void vfn_0x44_008F8C5A();
	virtual void vfn_0x48_008F8C5A();
	virtual void vfn_0x4c_008F8C5A();
	virtual void vfn_0x50_008F8C5A();
	virtual void vfn_0x54_008F8C5A();
	virtual void vfn_0x58_008F8C5A();
	virtual void vfn_0x5c_008F8C5A();
	virtual void vfn_0x60_008F8C5A();
	virtual void vfn_0x64_008F8C5A();
	virtual void vfn_0x68_008F8C5A();
	virtual bool GetFilePath(const cRZString *url, cRZString *path, const cRZString *directory);
};

// one document request (0x50 bytes, the element of the two request lists)
struct sDocumentRequest_008F8C5A
{
	sDocumentRequest_008F8C5A();    // 0x008F7284
	~sDocumentRequest_008F8C5A();   // 0x008F729B

	int id;
	int status;
	cRZString url;
	int state;        // 1: loaded
	int startTime;
	int percentDone;
	int ramPreference;
	bool field_0x2c;
	std::string data;
	int field_0x3c;
	sHTTPJob_008F8C5A *job;
	int field_0x44;
	cIGZMessageTarget2_008F8C5A *target;
	int userData;
};

// answers requests for some URLs without loading anything
class cDocumentSource_008F8C5A
{
public:
	virtual void vfn_0x00_008F8C5A();
	virtual void vfn_0x04_008F8C5A();
	virtual void vfn_0x08_008F8C5A();
	virtual void vfn_0x0c_008F8C5A();
	virtual void vfn_0x10_008F8C5A();
	virtual bool HandlesURL_008F8C5A(cRZURL_008F8C5A *url);
	virtual bool GetDocument_008F8C5A(cRZURL_008F8C5A *url, std::string *data);
};

// the first base (vtable at +0 of the object)
class cDocumentLoader_008F8C5A
{
public:
	virtual void vfn_0x00_008F8C5A();
	virtual void vfn_0x04_008F8C5A();
	virtual void vfn_0x08_008F8C5A();
	virtual void vfn_0x0c_008F8C5A();
	virtual int LoadScheme4_008F8C5A(cRZURL_008F8C5A *url, cIGZMessageTarget2_008F8C5A *target, int ramPreference, int userData);
	virtual int LoadScheme2_008F8C5A(cRZURL_008F8C5A *url, cIGZMessageTarget2_008F8C5A *target, int ramPreference, int userData, int flag);
	virtual int LoadScheme5_008F8C5A(cRZURL_008F8C5A *url, cIGZMessageTarget2_008F8C5A *target, int ramPreference, int userData);
	virtual int LoadScheme7_008F8C5A(cRZURL_008F8C5A *url, cIGZMessageTarget2_008F8C5A *target, int ramPreference, int userData);
	virtual void AddHTTPJobToCache_008F8C5A(sDocumentRequest_008F8C5A *request, sHTTPJob_008F8C5A *job);
	virtual int GetRAMPreference_008F8C5A(cRZURL_008F8C5A *url, int *ramPreference);
	virtual void RetrieveAnyPresentCookies_008F8C5A(sHTTPDocument_008F8C5A *document);
	virtual void vfn_0x2c_008F8C5A();
	virtual bool DoHTTPJobResultMessage(cIGZHTTPJobResultMessage_008F8C5A *message);
	virtual void vfn_0x34_008F8C5A();
	virtual void vfn_0x38();
	virtual void SendJobResultNotification_008F8C5A(cIGZMessageTarget2_008F8C5A *target, sDocumentRequest_008F8C5A *request);
};

// the service interface (vtable at +4); only the slot implemented here is named
class cIGZWWWSystem_008F8C5A
{
public:
	virtual void vfn_0x00_008F8C5A();
	virtual void vfn_0x04_008F8C5A();
	virtual void vfn_0x08_008F8C5A();
	virtual void vfn_0x0c_008F8C5A();
	virtual void vfn_0x10_008F8C5A();
	virtual void vfn_0x14_008F8C5A();
	virtual void vfn_0x18_008F8C5A();
	virtual void vfn_0x1c_008F8C5A();
	virtual void vfn_0x20_008F8C5A();
	virtual void vfn_0x24_008F8C5A();
	virtual void vfn_0x28();
	virtual void vfn_0x2c_008F8C5A();
	virtual void vfn_0x30_008F8C5A();
	virtual void vfn_0x34_008F8C5A();
	virtual void vfn_0x38();
	virtual void vfn_0x3c_008F8C5A();
	virtual int LoadDocument_008F8C5A(cRZURL_008F8C5A *url, cIGZMessageTarget2_008F8C5A *target, int ramPreference, int userData, int flag);
};

class cGZWWWSystem_008F8C5A : public cDocumentLoader_008F8C5A, public cIGZWWWSystem_008F8C5A
{
public:
	virtual bool DoHTTPJobResultMessage(cIGZHTTPJobResultMessage_008F8C5A *message);

private:
	char pad_0x08[0x2c - 0x08];
	int lastRequestID;
	cRZCriticalSection requestLock;
	cIGZMessageTarget2_008F8C5A *defaultTarget;
	int defaultUserData;
	std::list<sDocumentRequest_008F8C5A> httpRequests;
	std::list<sDocumentRequest_008F8C5A> waitingRequests;
	char pad_0x48[0x04];
	cNetCache_008F8C5A *cache;                          // +0x4c
	char pad_0x50[0x0c];
	std::list<cDocumentSource_008F8C5A *> documentSources;
};

#pragma code_seg(".text$008F8C5A")
bool cGZWWWSystem_008F8C5A::DoHTTPJobResultMessage(cIGZHTTPJobResultMessage_008F8C5A *message)
{
	bool found = false;
	sDocumentRequest_008F8C5A request;
	message->vfn_0x28();
	sHTTPJob_008F8C5A *job = message->GetJob();
	bool loaded = message->vfn_0x38() != 0;
	sHTTPDocument_008F8C5A *document = job ? job->document : 0;
	if (job)
	{
		requestLock.Lock();
		for (std::list<sDocumentRequest_008F8C5A>::iterator it = httpRequests.begin(); it != httpRequests.end(); ++it)
		{
			const sDocumentRequest_008F8C5A &candidate = *it;
			if (candidate.field_0x3c == job->id)
			{
				request = candidate;
				found = true;
				httpRequests.erase(it);
				break;
			}
		}
		requestLock.Unlock();
		if (found && request.target)
		{
			if (loaded && document)
			{
				if (request.ramPreference == 3)
				{
					// keep the data in a file
					if (!document->isFile)
					{
						cRZString path;
						std::string unused;   // (constructed and destroyed in the binary, too)
						if (cache->GetFilePath(&document->url, &path, 0))
						{
							cRZFile file(path);
							if (file.Open(2, 3, 1))
							{
								if (file.Write(document->data.begin(), document->data.size()))
								{
									document->isFile = true;
									RZStringToStd_008F8C5A(&path, &document->data);
								}
								file.Close();
							}
						}
					}
				}
				else if (document->isFile)
				{
					// load the file unless it is too large for the request
					cRZString path;
					RZStdToString_008F8C5A(document->data, path);
					cRZFile file(path);
					if (file.Open(1, 2, 1))
					{
						uint32_t length = file.Length();
						if (request.ramPreference == 0
							|| (request.ramPreference == 1 && length < 2000000)
							|| (request.ramPreference == 2 && length < 500000))
						{
							document->data.resize(length);
							if (file.Read(document->data.begin(), length))
								document->isFile = false;
							else
								RZStringToStd_008F8C5A(&path, &document->data);
						}
						file.Close();
					}
				}
				request.state = 1;
				request.percentDone = 100;
				request.field_0x2c = document->isFile;
				request.data = document->data;
				request.job = job;
				AddHTTPJobToCache_008F8C5A(&request, job);
				RetrieveAnyPresentCookies_008F8C5A(document);
			}
			else
			{
				request.state = 0;
				request.percentDone = 0;
				request.job = job;
			}
			SendJobResultNotification_008F8C5A(request.target, &request);
			request.target->Release();
			request.target = 0;

			// answer the other requests for the same document
			requestLock.Lock();
			if (!waitingRequests.empty())
			{
				std::list<sDocumentRequest_008F8C5A> finished;
				std::list<sDocumentRequest_008F8C5A>::iterator it = waitingRequests.begin();
				while (it != waitingRequests.end())
				{
					sDocumentRequest_008F8C5A &other = *it;
					if (request.url == other.url)
					{
						finished.push_back(other);
						std::list<sDocumentRequest_008F8C5A>::iterator removed = it++;
						waitingRequests.erase(removed);
					}
					else
						++it;
				}
				requestLock.Unlock();
				for (it = finished.begin(); it != finished.end(); ++it)
				{
					request.id = it->id;
					request.target = it->target;
					request.userData = it->userData;
					SendJobResultNotification_008F8C5A(request.target, &request);
					request.target->Release();
					request.target = 0;
				}
			}
			else
				requestLock.Unlock();
			if (document)
			{
				document->isFile = false;
				document->data.erase();
			}
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
