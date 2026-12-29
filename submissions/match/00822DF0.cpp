// flags: o2
#include <string.h>
#include <string>
#include "cIGZString.h"

class cRZString : public cIGZString, public std::string
{
public:
	cRZString();
	cRZString(const char *src);
	// One character (inferred from the bytes only). Both arguments are int, which selects the iterator constructor template of the string and its integer path.
	cRZString(int c) : std::string(1, c), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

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

// Splits the rest of a URL into its parts; the strings are the members the accessors return.
class cRZURL
{
public:
	bool ParseURLFTP(cRZString &url);

private:
	bool mAllowRelative;	// 0x00
	int mSchemeType;	// 0x04, 9 = relative
	char pad_0x08[0x6c - 0x08];
	cRZString mPath;	// 0x6c
	cRZString mParams;	// 0x80
	cRZString mQuery;	// 0x94
	cRZString mFragment;	// 0xa8
};

#pragma code_seg(".text$00822DF0")
// 0x00822DF0: an ftp URL has a path and, from a semicolon on, parameters. The "/" for an empty URL is erased with the rest of `url`, so the path stays empty.
bool cRZURL::ParseURLFTP(cRZString &url)
{
	mPath.erase();
	mParams.erase();
	mQuery.erase();
	mFragment.erase();
	if (url.size() == 0)
	{
		url = '/';
	}
	else
	{
		cRZString::size_type params = url.find(';');
		if (params < url.size())
		{
			mPath.assign(url.c_str(), params);
			mParams.assign(url.c_str() + params, url.size() - params);
		}
		else
			mPath = url;
	}
	url.erase();
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
