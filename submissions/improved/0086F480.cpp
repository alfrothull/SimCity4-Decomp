// flags: vc6pp
struct Processor {
    void (__cdecl *run)(Processor *processor, int count, void *workBuffer, void *output, int channel);
};
struct MixOutputs {
    void *workBuffer;
    void *input;
    int pad_0x08[4];
    void *speakers[4];
};
extern "C" {
extern MixOutputs DAT_00b529a8;
extern int DAT_00b53c20;                 // buffers since the last input
extern int *DAT_00b53000;                // configuration, big-endian: [n + 1] is the processor count for n speakers
extern Processor **DAT_00b53004;         // all processors
extern Processor **DAT_00b53014;         // by channel, from 1
extern int DAT_00b53018;                 // index of the input processor
extern int DAT_00b5301c;                 // speakers the configuration was made for
extern float DAT_00b53020[256];          // effect input buffer
extern unsigned char DAT_00b52885;       // speakers
extern char DAT_00b10d78[][6][6][6];     // by configured speakers - 1, speakers - 1, speaker: the other speakers that share its processor
extern void (__cdecl *DAT_00b52a7c)(int count, float level, void *src, void *dst);
int __cdecl FUN_008723a0(void *data, int bytes);
void __cdecl MssInit_872C80(Processor *source, void *out);
void __cdecl FUN_008688b0(void *dst, int bytes);
}
#pragma code_seg(".text$0086F480")
// Effect kind 1 (configuration mode 10): runs the configured processors on the effect input and adds each result to
// every speaker that shares it. Off after 3000 silent buffers.
extern "C" void __cdecl FUN_0086f480(int count)
{
    int done[6] = {0};

    DAT_00b53c20++;
    void *work = DAT_00b529a8.workBuffer;
    void *output = DAT_00b529a8.input;
    if (DAT_00b53c20 >= 3000)
        return;
    if (FUN_008723a0(&DAT_00b53000[DAT_00b5301c + 1], 4) != 0) {
        MssInit_872C80(DAT_00b53004[DAT_00b53018], DAT_00b53020);
        for (int i = 0; i < DAT_00b52885; i++) {
            Processor *processor;
            int *played = &done[-1];    // by channel, from 1
            int channel = i + 1;
            if (played[channel] == 0 && (processor = DAT_00b53014[channel]) != 0) {
                processor->run(processor, count, work, output, channel);
                DAT_00b52a7c(count, 1.0f, output, DAT_00b529a8.speakers[i]);
                played[channel] = 1;
                char *shared = DAT_00b10d78[DAT_00b5301c - 1][DAT_00b52885 - 1][i];
                for (int n = 0; n < DAT_00b52885; n++) {
                    if (*shared >= 0) {
                        DAT_00b52a7c(count, 1.0f, output, DAT_00b529a8.speakers[*shared]);
                        done[*shared] = 1;
                    }
                    shared++;
                }
            }
        }
    }
    FUN_008688b0(DAT_00b53020, count * 4);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 0086F480
