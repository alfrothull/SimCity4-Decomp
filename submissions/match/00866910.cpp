// flags: vc6pp
// Processes a ramp node: new arguments set up a ramp from the current result to the target, later calls with the
// same duration and target move the result along it. The current value is kept with 36 fraction bits.
struct RampNode
{
    void *def;            // 0x00
    int pad_0x04[2];
    int *args;            // 0x0c  duration, amount to advance per call, target
    int result;           // 0x10
    int duration;         // 0x14  arguments the running ramp was set up with
    int start;            // 0x18
    int target;           // 0x1c
    int pad_0x20[5];
    __int64 *step;        // 0x34  change of value for each unit of args[1]
    __int64 *value;       // 0x38
};
extern int g_rate_B5089C;

#pragma code_seg(".text$00866910")
void __cdecl OpRamp_00866910(RampNode *n)
{
    if (n->args[2] == n->result)
        return;
    if (n->args[2] == n->target && n->args[0] == n->duration) {
        int up = n->result < n->target;
        *n->value += *n->step * n->args[1];
        n->result = (int)(*n->value >> 36);
        if ((up && n->result > n->target) || (!up && n->result < n->target))
            n->result = n->target;
        return;
    }
    n->start = n->result;
    *n->value = (__int64)n->start << 36;
    n->target = n->args[2];
    n->duration = n->args[0];
    if (n->duration <= 0) {
        n->result = n->target;
        return;
    }
    *n->step = (__int64)(n->target - n->start) * g_rate_B5089C << 24;
    *n->step /= n->duration;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
