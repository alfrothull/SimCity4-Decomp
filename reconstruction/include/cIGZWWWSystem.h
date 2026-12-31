#ifndef SC4_CIGZWWWSYSTEM_H
#define SC4_CIGZWWWSYSTEM_H
// cIGZWWWSystem (IID 0x449B1912): 32 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZMessageTarget2;
class cIGZWWWSystemURLHandler;
class cRZCookieManager;
class cRZHTTPClient;
class cRZString;
class cRZURL;
struct NetworkFileCache;

class cIGZWWWSystem : public cIGZUnknown
{
public:
	class Job;

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool PostInit() = 0;
	virtual void SetDefaultNotificationTarget(cIGZMessageTarget2 *pTarget) = 0;
	virtual cIGZMessageTarget2 *GetDefaultNotificationTarget() = 0;
	virtual void SetDefaultCustomData(void *pData) = 0;
	virtual void *GetDefaultCustomData() = 0;
	virtual bool GetCacheDirectory(cRZString &directoryOut) = 0;   // slot 10
	virtual bool SetCacheDirectory(const cRZString &directory) = 0;
	virtual void SetCookieUsage(bool useCookies) = 0;
	virtual bool GetCookieUsage() = 0;
	virtual void SetCacheUsage(bool useCache) = 0;
	virtual bool GetCacheUsage() = 0;
	virtual uint32_t LoadDocument(const cRZString &url, cIGZMessageTarget2 *pTarget, int32_t ramDataPreference, void *pCustomData, bool bUnknown) = 0;   // slot 17
	virtual uint32_t LoadDocument(cRZURL &url, cIGZMessageTarget2 *pTarget, int32_t ramDataPreference, void *pCustomData, bool bUnknown) = 0;   // slot 16
	virtual uint32_t GetDocumentLoadStatus(uint32_t jobID) = 0;
	virtual Job *GetJob(uint32_t jobID) = 0;
	virtual uint32_t HTTPClientJobIDFromWWWSystemJobID(uint32_t jobID) = 0;   // slot 20
	virtual uint32_t FTPClientJobIDFromWWWSystemJobID(uint32_t jobID) = 0;
	virtual bool CancelDocumentLoadRequest(uint32_t jobID) = 0;
	virtual uint32_t CancelAllDocumentLoadRequests() = 0;
	virtual bool IsVisitedURL(const cRZString &url) = 0;
	virtual bool AddURLHandler(cIGZWWWSystemURLHandler *pHandler) = 0;
	virtual void RemoveURLHandler(cIGZWWWSystemURLHandler *pHandler) = 0;
	virtual void RemoveAllURLHandlers() = 0;
	virtual cRZHTTPClient *GetHTTPClient() = 0;
	virtual void *GetFTPClient() = 0;
	virtual NetworkFileCache *GetNetworkFileCache() = 0;   // slot 30
	virtual cRZCookieManager *GetCookieManager() = 0;
};

#endif
