// flags: /O2 /G6
class cSC4GameDataRegistry_00475630_00475630;
struct tDataNode_00475630_00475630;

typedef char (__cdecl *tNodeVisitor_00475630)(tDataNode_00475630_00475630 *node, void *context);

char __cdecl DumpNode_00475330_00475630(tDataNode_00475630_00475630 *node, void *context); // 0x475330

class cSC4GameDataRegistry_00475630_00475630
{
public:
	void DebugDumpRecursive(tDataNode_00475630_00475630 *root);
	char VisitSubTree_00475630(tDataNode_00475630_00475630 *root, tNodeVisitor_00475630 visitor_00475630, void *context); // 0x474DE0, does not use this
};

struct cDumpSubTreeVisitor_00475630_00475630
{
	cDumpSubTreeVisitor_00475630_00475630(cSC4GameDataRegistry_00475630_00475630 *owner) : registry(owner) {}
	cSC4GameDataRegistry_00475630_00475630 *registry;
};

#pragma code_seg(".text$00475630")
void cSC4GameDataRegistry_00475630_00475630::DebugDumpRecursive(tDataNode_00475630_00475630 *root)
{
	if (root)
	{
		cDumpSubTreeVisitor_00475630_00475630 visitor_00475630(this);
		VisitSubTree_00475630(root, DumpNode_00475330_00475630, &visitor_00475630);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
