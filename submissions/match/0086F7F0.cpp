// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
struct Filter
{
    int (*fn)(Filter *filter, int count, short *out, float *in, int channels);
};
struct Stream
{
    char pad_0x00[8];
    Filter *filter;         // 0x08
    char pad_0x0c[0x1a - 0xc];
    unsigned char channels; // 0x1a
};
#pragma code_seg(".text$0086F7F0")
// Converts float samples to clamped 16-bit. Adding 1.5 * 2^23 leaves the integer value in the low mantissa bits.
int FUN_0086f7f0(Stream *stream, int n, float *in, short *out)
{
    short *dst = out;
    if (stream->filter)
    {
        int result = stream->filter->fn(stream->filter, n, out, in, stream->channels);
        if (result <= 0)
            return result;
    }
    float *end = in + n;
    while (in < end)
    {
        *in += 12582912.0f;
        unsigned sample = *reinterpret_cast<unsigned *>(in++) & 0xfffff;
        if (sample > 0x7fff && sample < 0xf8000)
            sample = sample < 0x80000 ? 0x7fff : 0xffff8000;
        *dst++ = static_cast<short>(sample);
    }
    return n;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
