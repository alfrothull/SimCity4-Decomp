// flags: o1
#include <stddef.h>
#include <stdlib.h>
#pragma intrinsic(_byteswap_ulong)
class MpegDecoder {
public:
    virtual ~MpegDecoder();
    virtual int ReadHeader();
    virtual int CheckHeader();
    int ProcessHeader(unsigned long header);

    char pad_0x4[0x24a4 - 0x4];
    const unsigned char *data;
    char pad_0x24a8[0x4a3c - 0x24a8];
    unsigned long savedHeader;
};
typedef char CheckData[offsetof(MpegDecoder, data) == 0x24a4 ? 1 : -1];
typedef char CheckSavedHeader[offsetof(MpegDecoder, savedHeader) == 0x4a3c ? 1 : -1];
#pragma code_seg(".text$00A66A31")
// Returns 1 when the header is not usable.
int MpegDecoder::CheckHeader()
{
    unsigned long header;
    if (!data)
        header = savedHeader;
    else
        header = *reinterpret_cast<const unsigned long *>(data);
    header = _byteswap_ulong(header);
    return ProcessHeader(header) == -1;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A66A31
