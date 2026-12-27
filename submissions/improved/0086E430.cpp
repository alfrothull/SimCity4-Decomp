// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
struct QueueEntry
{
    int f00;
    int length : 31;            // 0x04
    int last : 1;
    int buffers[4];             // 0x08  one per channel
};
struct SndStreamQueue
{
    int handle;                 // 0x00
    int f04;
    short pos[4];               // 0x08  read index per channel
    short count[4];             // 0x10  entries left per channel
    short size;                 // 0x18
    char channel;               // 0x1a  the channel that releases entries
    char flag;                  // 0x1b
    short release;              // 0x1c  next entry to release
    short f1e;
    int queued;                 // 0x20
    int consumed;               // 0x24
    int f28;
    int notify;                 // 0x2c
    char pad_0x30[0x4c - 0x30];
    QueueEntry entries[1];      // 0x4c
};
struct SndEvent { short type; short id; int buffer; };
extern int DAT_00b52a98;            // event count
extern SndEvent DAT_00b52a9c[];
extern SndStreamQueue *DAT_00b52d9c[];
__forceinline void ReleaseEntry(SndStreamQueue *queue, int id)
{
    QueueEntry *entry = &queue->entries[queue->release];
    if (queue->notify != 0)
    {
        DAT_00b52a9c[DAT_00b52a98].type = 1;
        DAT_00b52a9c[DAT_00b52a98].id = static_cast<short>(id);
        SndEvent *event = &DAT_00b52a9c[DAT_00b52a98];
        event->buffer = entry->buffers[0];
        DAT_00b52a98++;
    }
    queue->release++;
    if (queue->release >= queue->size)
        queue->release = 0;
}
#pragma code_seg(".text$0086E430")
// Returns the channel's next block, or 0 when its queue is empty (-1 for an entry without a buffer).
int FUN_0086e430(int id, int channel, int *length, int *last)
{
    SndStreamQueue *queue = DAT_00b52d9c[id];
    if (queue->count[channel] == 0)
    {
        if (channel == queue->channel && queue->flag == 0 && queue->pos[channel] != queue->release)
            ReleaseEntry(queue, id);
        return 0;
    }
    QueueEntry *entry = &queue->entries[queue->pos[channel]];
    *length = entry->length;
    *last = entry->last;
    if (channel == queue->channel)
    {
        if (queue->pos[channel] != queue->release)
            ReleaseEntry(queue, id);
        queue->queued -= entry->length;
        queue->consumed += entry->length;
    }
    queue->pos[channel]++;
    if (queue->pos[channel] >= queue->size)
        queue->pos[channel] = 0;
    queue->count[channel]--;
    if (queue->count[channel] == 0 && channel == queue->channel)
        queue->flag = 0;
    int buffer = entry->buffers[channel];
    if (buffer == 0)
        buffer = -1;
    return buffer;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 0086E430
// cleaner: real queue, entry and event structs, bit fields; the position wraps before the count is decremented, as in the original
