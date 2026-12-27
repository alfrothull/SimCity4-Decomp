// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
struct NodeType { void *proc; unsigned char descSize; unsigned char instSize; short kind; };
struct Port { void *conns; short count; };
struct NodeDesc
{
    int id;                             // 0x00
    unsigned char type;                 // 0x04
    unsigned char nInputs;              // 0x05
    unsigned char nPorts;               // 0x06
    char pad_0x07;
    Port *ports;                        // 0x08
    union                               // 0x0c  parameters, by node type
    {
        int count;
        struct { int start; int end; int external; unsigned char bytesPerSample; } wave;
        struct { int ifSet; int ifClear; unsigned char flag; } select;
    };
};
struct Link { int value; int *target; };
struct Node
{
    NodeDesc *desc;                     // 0x00
    unsigned char nInputs;              // 0x04
    unsigned char ready;                // 0x05
    unsigned short nLinks;              // 0x06
    Link *links;                        // 0x08
    char *inputs;                       // 0x0c
    union                               // 0x10  state, by node type
    {
        char *table;
        int selected;
        struct { int pad_0x10; char *buffer; char *read; char *write; } delay;
        struct { int pad_0x10; int handle; char *values; } event;
        struct { char pad_0x10[0x24]; unsigned int first; unsigned int second; } aligned;
    };
};
struct GraphInst
{
    int handle;                         // 0x00
    unsigned char active;               // 0x04
    char pad_0x05[3];
    char *nodes;                        // 0x08
    int nRoots;                         // 0x0c
    Node **roots;                       // 0x10
    Link *links;                        // 0x14
    char *end;                          // 0x18
};
struct InstanceList { GraphInst **slots; short count; };
struct Graph
{
    short id;                           // 0x00
    short maxInstances;                 // 0x02
    short nodeCount;                    // 0x04
    short pad_0x06;
    int pad_0x08;
    NodeDesc *nodes;                    // 0x0c
    InstanceList *instances;            // 0x10
};
struct ModuleBank { char pad_0x00[2]; signed char version; };
extern NodeType DAT_00b106d0[];
extern int DAT_00b5089c;                // module update rate
void *SNDMEMI_allocz(int size);
void FUN_008688b0(void *block, int size);
void FUN_00867200(Graph *graph, GraphInst *inst);
void FUN_00866e70(Graph *graph, GraphInst *inst);
#pragma code_seg(".text$00866A40")
int __cdecl SNDAEMSI_createinstance(ModuleBank *bank, Graph *graph, int handle)
{
    int nodeBytes = 0;
    if (graph->instances->count >= graph->maxInstances)
        return -9;
    int slot;
    for (slot = 0; slot < graph->maxInstances; slot++)
    {
        if (graph->instances->slots[slot] == 0)
            break;
    }
    NodeDesc *desc = graph->nodes;
    int size = sizeof(GraphInst);
    int nodeCount = graph->nodeCount;
    for (int n = 0; n < nodeCount; n++)
    {
        unsigned int instSize = DAT_00b106d0[desc->type].instSize;
        nodeBytes += instSize;
        size += instSize + desc->nInputs * 4;
        if (desc->type == 10)
            size += desc->count * 4;
        else if (desc->type == 0x13)
            size += desc->count / DAT_00b5089c * 2 + 4;
        else if (desc->type == 8 && desc->wave.external == 0 && desc->wave.bytesPerSample == 2)
            size += (desc->wave.end - desc->wave.start) * 2 + 4;
        else if (desc->type == 0x19)
            size += desc->count * 2 + 2;
        else if (desc->type == 0x1d)
            size += desc->count * 4;
        desc = (NodeDesc *)((char *)desc + DAT_00b106d0[desc->type].descSize);
    }
    char *data = (char *)SNDMEMI_allocz(size);
    graph->instances->slots[slot] = (GraphInst *)data;
    GraphInst *inst = graph->instances->slots[slot];
    FUN_008688b0(data, size);
    data += sizeof(GraphInst);
    inst->nodes = data;
    inst->active = 0;
    inst->handle = handle;
    desc = graph->nodes;
    data += nodeBytes;
    Node *node = (Node *)inst->nodes;
    for (int i = 0; i < graph->nodeCount; i++)
    {
        node->desc = desc;
        node->inputs = data;
        data += desc->nInputs * 4;
        if (desc->type == 10)
        {
            node->table = data;
            data += desc->count * 4;
        }
        else if (desc->type == 0x13)
        {
            node->delay.buffer = data;
            data += desc->count / DAT_00b5089c * 2 + 2;
            if ((unsigned int)data & 2)
                data += 2;
            node->delay.read = node->delay.buffer;
            node->delay.write = node->delay.buffer;
        }
        else if (desc->type == 8 && desc->wave.external == 0 && desc->wave.bytesPerSample == 2)
        {
            int samples = desc->wave.end - desc->wave.start + 1;
            node->delay.buffer = data;
            data += samples * 2;
            if ((unsigned int)data & 2)
                data += 2;
        }
        else if (desc->type == 0x19)
        {
            node->delay.buffer = data;
            data += desc->count * 2;
            if ((unsigned int)data & 2)
                data += 2;
        }
        else if (desc->type == 0x12)
            node->event.handle = -1;
        else if (desc->type == 0x1c)
            node->event.handle = handle;
        else if (desc->type == 0x1d)
        {
            node->event.handle = handle;
            node->event.values = data;
            data += desc->count * 4;
        }
        else if (desc->type == 0x1f)
        {
            unsigned int address = ((unsigned int)node + 0x27) / 8 * 8;
            node->aligned.first = address;
            node->aligned.second = address + 8;
        }
        else if (desc->type == 7)
        {
            if (desc->select.flag > 0)
                node->selected = desc->select.ifSet;
            else
                node->selected = desc->select.ifClear;
        }
        node = (Node *)((char *)node + DAT_00b106d0[desc->type].instSize);
        desc = (NodeDesc *)((char *)desc + DAT_00b106d0[desc->type].descSize);
    }
    inst->active = 1;
    graph->instances->count++;
    if (bank->version > 7)
        FUN_00867200(graph, inst);
    else
        FUN_00866e70(graph, inst);
    return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
