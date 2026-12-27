// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
struct GraphInst { int handle; unsigned char active; char pad_0x05[3]; char *nodes; };
struct InstanceList { GraphInst **slots; short count; int *nodeOffsets; };
struct Graph
{
    short id;                           // 0x00
    short maxInstances;                 // 0x02
    int pad_0x04;
    int module;                         // 0x08  event module the graph answers to
    void *nodes;                        // 0x0c
    InstanceList *instances;            // 0x10
};
struct GraphV8 : Graph { int nLinks; int nRoots; };
struct ModuleBank
{
    char pad_0x00[2];
    signed char version;                // 0x02  8 and up: graphs are GraphV8
    char pad_0x03[9];
    int graphCount;                     // 0x0c
    void *graphs;                       // 0x10
    short id;                           // 0x14
};
struct EventRef { char pad_0x00[8]; short bankId; short pad_0x0a; unsigned short graph; unsigned short node; };
struct EventList { int *events; short count; };
struct ModuleEvents { char pad_0x00[8]; EventList start; EventList change; EventList stop; };
struct Module { char pad_0x00[0x14]; EventRef *eventRefs; ModuleEvents *events; };
struct EventNode { char pad_0x00[0x10]; int triggered; };
extern ModuleBank **DAT_00b508a4;
extern Module *DAT_00b508a0;
int __cdecl SNDAEMSI_createinstance(ModuleBank *bank, Graph *graph, int handle);
#pragma code_seg(".text$00865A00")
int __cdecl FUN_00865a00(int module, int kind, int handle)
{
    int result = -8;
    ModuleEvents *events = &DAT_00b508a0->events[module];
    EventList *list;
    if (kind == 0)
        list = &events->start;
    else if (kind == 1)
        list = &events->change;
    else
        list = &events->stop;
    if (list == 0)
        return -8;
    int status = 0;
    for (int i = 0; i < list->count; i++)
    {
        EventRef *ref = &DAT_00b508a0->eventRefs[list->events[i]];
        int slot;
        for (slot = 0; slot < 16; slot++)
        {
            if (DAT_00b508a4[slot] && DAT_00b508a4[slot]->id == ref->bankId)
                break;
        }
        if (slot >= 16)
            continue;
        ModuleBank *bank = DAT_00b508a4[slot];
        Graph *graph;
        if (bank->version >= 8)
            graph = &((GraphV8 *)bank->graphs)[ref->graph];
        else
            graph = &((Graph *)bank->graphs)[ref->graph];
        int k;
        if (graph->module == module)
        {
            if (ref->node == 0)
            {
                if (kind != 0)
                    continue;
                status = SNDAEMSI_createinstance(bank, graph, handle);
                if (status < 0)
                    continue;
                result = status;
                for (k = 0; k < graph->maxInstances; k++)
                {
                    GraphInst *inst = graph->instances->slots[k];
                    if (inst && inst->handle == handle)
                    {
                        ((EventNode *)(inst->nodes + graph->instances->nodeOffsets[ref->node]))->triggered = 1;
                        inst->active = 1;
                    }
                }
            }
            else
            {
                for (k = 0; k < graph->maxInstances; k++)
                {
                    GraphInst *inst = graph->instances->slots[k];
                    if (inst && inst->handle == handle)
                    {
                        ((EventNode *)(inst->nodes + graph->instances->nodeOffsets[ref->node]))->triggered = 1;
                        inst->active = 1;
                        result = 0;
                    }
                }
            }
        }
        else
        {
            for (k = 0; k < graph->maxInstances; k++)
            {
                GraphInst *inst = graph->instances->slots[k];
                if (inst)
                {
                    ((EventNode *)(inst->nodes + graph->instances->nodeOffsets[ref->node]))->triggered = 1;
                    inst->active = 1;
                    result = 0;
                }
            }
        }
    }
    if (result < 0 && status < 0)
        result = status;
    return result;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00865A00
