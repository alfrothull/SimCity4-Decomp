// flags: vc6pp
struct SndVoice {                  // 0x80 bytes
    int handle;                 // 0x00  -1 for a linked voice
    short linked[4];            // 0x04  voices of the same sound, one per channel, itself first
    char pad_0x0c[0x16];
    unsigned char group;        // 0x22
    unsigned char groupOwner;   // 0x23
    short parent;               // 0x24  first voice of the sound, -1 for the first one
    unsigned char priority;     // 0x26
    char pad_0x27;
    unsigned int stamp;         // 0x28
    char pad_0x2c[0x31];
    char state;                 // 0x5d  0: free
    char pad_0x5e[0x22];
};
struct VoiceList {              // 0xB52A84
    short voices[4];
    int serial;                 // 0x08  upper bits of the next handle
};
extern "C" {
extern SndVoice *DAT_00b50ae4;
extern int DAT_00b50a84;        // time stamp
extern VoiceList DAT_00b52a84;
extern char DAT_00b5094c;       // equal priority may steal a voice
void __cdecl FUN_00867cd0(int handle);              // stops a sound
}
extern short DAT_00b52a84_0086C390[];   // VoiceList::voices
#pragma code_seg(".text$0086C390")
unsigned SndContains_0086C390(int value, int count)
{
	int i = 0;
	if (0 < count) {
		do {
			if (DAT_00b52a84_0086C390[i] == value)
				return 1;
			i++;
		} while (i < count);
	}
	return 0;
}
#pragma code_seg()
#pragma code_seg(".text$0086C3C0")
// Reserves count voices between first and end: free ones first (longest unused), then the ones with the lowest
// priority, which are stopped. Links them, stores the new handle and returns the first voice, or -9.
int __cdecl FUN_0086c3c0(int count, int priority, int *handle, int first, int end)
{
    int found = 0;
    int result = -9;
    int i, k;
    int best;
    unsigned int bestStamp;
    int limit;
    for (i = 0; i < count; i++)
        DAT_00b52a84.voices[i] = -1;
    DAT_00b52a84.serial += 0x100;
    if (DAT_00b52a84.serial < 0)
        DAT_00b52a84.serial = 0;
    for (k = 0; k < count; k++) {
        best = -1;
        bestStamp = 0xffffffff;
        for (i = first; i < end; i++) {
            if (DAT_00b50ae4[i].state == 0 && !SndContains_0086C390(i, found) && DAT_00b50ae4[i].stamp < bestStamp) {
                bestStamp = DAT_00b50ae4[i].stamp;
                best = i;
            }
        }
        if (best >= 0)
            DAT_00b52a84.voices[found++] = best;
    }
    for (k = found; k < count; k++) {
        if (DAT_00b5094c == 0)
            limit = priority - 1;
        else
            limit = priority;
        best = -1;
        bestStamp = 0xffffffff;
        for (i = first; i < end; i++) {
            if (!SndContains_0086C390(i, found) && DAT_00b50ae4[i].priority < 101) {
                if (DAT_00b50ae4[i].priority < limit) {
                    bestStamp = DAT_00b50ae4[i].stamp;
                    limit = DAT_00b50ae4[i].priority;
                    best = i;
                } else if (DAT_00b50ae4[i].priority == limit && DAT_00b50ae4[i].stamp < bestStamp) {
                    bestStamp = DAT_00b50ae4[i].stamp;
                    best = i;
                }
            }
        }
        if (best >= 0) {
            DAT_00b52a84.voices[found++] = best;
            if (found >= count)
                break;
        }
    }
    if (found == count) {
        int sorted;
        do {
            sorted = 1;
            for (k = 0; k < count - 1; k++) {
                if (DAT_00b52a84.voices[k] > DAT_00b52a84.voices[k + 1]) {
                    int swap = DAT_00b52a84.voices[k];
                    DAT_00b52a84.voices[k] = DAT_00b52a84.voices[k + 1];
                    DAT_00b52a84.voices[k + 1] = swap;
                    sorted = 0;
                }
            }
        } while (!sorted);
        *handle = DAT_00b52a84.voices[0] | DAT_00b52a84.serial;
        result = DAT_00b52a84.voices[0];
        for (k = 0; k < found; k++) {
            SndVoice *voice = &DAT_00b50ae4[DAT_00b52a84.voices[k]];
            int oldHandle = voice->handle;
            if (voice->state) {
                if (oldHandle < 0)
                    oldHandle = DAT_00b50ae4[voice->parent].handle;
                FUN_00867cd0(oldHandle);
            }
            voice->state = 1;
            voice->stamp = DAT_00b50a84;
            voice->priority = priority;
        }
        DAT_00b50ae4[DAT_00b52a84.voices[0]].handle = *handle;
        DAT_00b50ae4[DAT_00b52a84.voices[0]].linked[0] = DAT_00b52a84.voices[0];
        DAT_00b50ae4[DAT_00b52a84.voices[0]].parent = -1;
        for (k = 1; k < found; k++) {
            DAT_00b50ae4[DAT_00b52a84.voices[0]].linked[k] = DAT_00b52a84.voices[k];
            DAT_00b50ae4[DAT_00b52a84.voices[k]].handle = -1;
            DAT_00b50ae4[DAT_00b52a84.voices[k]].parent = DAT_00b52a84.voices[0];
        }
    }
    return result;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// merge-into: src/vc6pp/_unsorted/SUB12281540_0086C390_MU.cpp
// merge-vas: 0086C3C0
