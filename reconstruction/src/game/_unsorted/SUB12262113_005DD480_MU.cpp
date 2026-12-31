// codegen-only: the expanded string constructors store only the cRZString vtable;
// plain form tested (1483 bytes, rel 0.07).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include <vector>
#include "cRZAutoRefCount.h"
#include "cGZPersistResourceKey.h"
#include "cRZFile.h"
#include "cIGZBuffer.h"
#include "cIGZPersistDBSegment.h"

typedef void *HANDLE;

// The game's vector passes the fill value of resize() on by reference (0x00478AA0 and 0x004610A0), the build's
// STLport takes it by value. Bodies written from those two functions.
class cByteVector_005DD480 : public std::vector<uint8_t>
{
public:
	void resize(size_type newSize, const uint8_t &value)   // 0x004610A0
	{
		if (newSize < size())
			erase(begin() + newSize, end());
		else
			insert(end(), newSize - size(), value);
	}
	void resize(size_type newSize)   // 0x00478AA0
	{
		resize(newSize, uint8_t());
	}
};

extern const char *DAT_00b0a858_005DD480;   // the default picture extension

bool ReadStringRecord_005DD480(cIGZPersistDBSegment *segment, uint32_t group, uint32_t instance, cIGZString *text);   // 0x005DBE20
bool RZGetFileExtension_005DD480(const cIGZString &path, cIGZString &extension);   // 0x00918417
bool LoadPicture_005DD480(const cIGZString &path, void **buffer);   // 0x005DC910

// writes the record in `data` to the temporary file and loads the picture from it
#define LOAD_PICTURE_005DD480(picture) \
	cRZFile file(tempPath); \
	if (file.Open(2, 3, 1)) \
	{ \
		loaded = file.Write(data, size); \
		file.Close(); \
		if (loaded) \
			loaded = LoadPicture_005DD480(tempPath, picture.AsPPVoid()); \
	}

#pragma code_seg(".text$005DD480")
// reads the pictures of a region view record (instances 0, 2, 4 and 6)
bool ReadRegionPictures_005DD480(cIGZPersistDBSegment *segment, cIGZBuffer **first, cIGZBuffer **second, cIGZBuffer **third, cIGZBuffer **fourth)
{
	*first = 0;
	*second = 0;
	bool loaded = false;
	cRZAutoRefCount<cIGZBuffer> picture1;
	cRZAutoRefCount<cIGZBuffer> picture2;
	cRZAutoRefCount<cIGZBuffer> picture3;
	cRZAutoRefCount<cIGZBuffer> picture4;
	cGZPersistResourceKey key(0x8a2482b9, 0x4a2482bb, 0);
	if (segment->TestForRecord(key))
	{
		cRZString tempPath;
		cRZString extension(DAT_00b0a858_005DD480);
		cRZString originalPath;
		if (ReadStringRecord_005DD480(segment, 0x4a2482bb, 1, &originalPath))
			RZGetFileExtension_005DD480(originalPath, extension);
		if (cRZFile::MakeTempPathName(tempPath, &extension))
		{
			uint32_t size = segment->GetRecordSize(key);
			cByteVector_005DD480 buffer;
			if (size < 5000000)
			{
				buffer.resize(size);
				uint8_t *data = buffer.begin();
				if (segment->ReadRecord(key, data, size) < 5000000)
				{
					{
						LOAD_PICTURE_005DD480(picture1)
					}
					if (loaded)
					{
						key.instance = 2;
						if (segment->TestForRecord(key))
						{
							size = segment->GetRecordSize(key);
							if (size < 5000000)
							{
								buffer.resize(size);
								data = buffer.begin();
								if (segment->ReadRecord(key, data, size) < 5000000)
								{
									LOAD_PICTURE_005DD480(picture2)
								}
							}
						}
						if (loaded && third)
						{
							key.instance = 4;
							if (segment->TestForRecord(key))
							{
								size = segment->GetRecordSize(key);
								if (size < 5000000)
								{
									buffer.resize(size);
									data = buffer.begin();
									if (segment->ReadRecord(key, data, size) < 5000000)
									{
										LOAD_PICTURE_005DD480(picture3)
									}
								}
							}
						}
						if (loaded && fourth)
						{
							key.instance = 6;
							if (segment->TestForRecord(key))
							{
								size = segment->GetRecordSize(key);
								if (size < 5000000)
								{
									buffer.resize(size);
									data = buffer.begin();
									if (segment->ReadRecord(key, data, size) < 5000000)
									{
										LOAD_PICTURE_005DD480(picture4)
									}
								}
							}
						}
					}
				}
			}
			cRZFile::Remove(tempPath);
		}
	}
	if (loaded)
	{
		if (picture1)
			picture1->AddRef();
		*first = picture1;
		if (picture2)
			picture2->AddRef();
		*second = picture2;
		if (third)
		{
			if (picture3)
				picture3->AddRef();
			*third = picture3;
		}
		if (fourth)
		{
			if (picture4)
				picture4->AddRef();
			*fourth = picture4;
		}
	}
	return loaded;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// submitted: noratheexplora; model Claude Opus 5.6
