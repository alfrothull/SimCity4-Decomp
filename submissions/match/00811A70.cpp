// Reads 16-bit samples from the ring buffer of a sound source (class of the matched 0x00811BB0; names inferred).
#include <string.h>
#include <vector>
#pragma intrinsic(memcpy)

class cRZCriticalSection
{
public:
	virtual void vfn_0x00();
	virtual void Lock();                            // +0x04
	virtual void Unlock();                          // +0x08
private:
	int mCount;                                     // +0x04
};
class cClass00ABF478
{
public:
	virtual void vfn_0x00();                       // 0x00811570
	int Read(void *target, int size);              // slot 14 (+0x38) of the vtable, declared as a plain member here

private:
	std::vector<short> mSamples;                   // +0x04
	std::vector<short>::iterator mRead;            // +0x10
	std::vector<short>::iterator mWrite;           // +0x14
	cRZCriticalSection mLock;                      // +0x18
};

#pragma code_seg(".text$00811A70")
int cClass00ABF478::Read(void *target, int size)
{
	mLock.Lock();
	if (mRead != mWrite)
	{
		int contiguous;     // bytes that can be read before the end of the array
		if (mRead < mWrite)
		{
			contiguous = (mWrite - mRead) * 2;
			if (size > contiguous)
				size = contiguous;
		}
		else
		{
			contiguous = (mSamples.end() - mRead) * 2;
			int head = (mWrite - mSamples.begin()) * 2;
			if (size > head + contiguous)
				size = head + contiguous;
		}
		if (size <= contiguous)
		{
			memcpy(target, mRead, size);
			mRead += size >> 1;
			if (mRead == mSamples.end())
				mRead = mSamples.begin();
		}
		else
		{
			memcpy(target, mRead, contiguous);
			const unsigned int rest = size - contiguous;
			memcpy(static_cast<char *>(target) + contiguous, mSamples.begin(), rest);
			mRead = mSamples.begin() + rest / 2;
		}
	}
	else
		size = 0;
	mLock.Unlock();
	return size;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
