#include "models/RZString.h"
class cIGZIStream_00622620;
bool __cdecl ReadLine_00622620(cIGZIStream_00622620 *file, cRZString *line);   // 0x00622240
class cSC4FileTokenizer_00622620 {
public:
    const char *GetToken();
    void *vt; cIGZIStream_00622620 *file; int pad_0x8; cRZString line; cRZString token;
    bool eof; bool pushedBack;
};
#pragma code_seg(".text$00622620")
const char *cSC4FileTokenizer_00622620::GetToken()
{
    if (pushedBack)
    {
        pushedBack = false;
        return token.c_str();
    }
    if (eof)
        return 0;
    do
    {
        if (line.empty())
        {
            bool done = false;
            do
            {
                eof = !ReadLine_00622620(file, &line);
                if (eof)
                    done = true;
                if (!line.empty() && line[0] != ';')
                {
                    line.push_back(',');
                    done = true;
                }
            }
            while (!done);
        }
        if (eof)
            break;
        token = line.SplitToken(",");
        if (!token.empty())
            return token.c_str();
    } while (!eof);
    return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
