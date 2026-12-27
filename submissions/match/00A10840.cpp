// flags: icl
#include <string.h>
extern void *__stdcall gx_Alloc(unsigned bytes);   // 0x0090CD3D

struct ShapeEntry { char data[0x58]; };
struct ShapeGroup { int count; ShapeEntry entries[1]; };
struct GINSTANCE { int signature, size, frames, framenum; void *gstream; ShapeGroup *gref; };

#define SHAPE_INSTANCE_SIGNATURE 0x53485049

#pragma code_seg(".text$00A10840")
// Opens a shape file for writing: allocates an empty shape group with one entry per frame and the instance that refers to it.
// Returns 1 and stores the instance, or 0 when there is no memory.
int __stdcall gx_A10840(GINSTANCE **out, void *stream, int, int frames)
{
	int ok = 0;
	unsigned bytes = frames * sizeof(ShapeEntry) + 4;
	ShapeGroup *group = 0;
	GINSTANCE *instance;

	group = (ShapeGroup *)gx_Alloc(bytes);
	if (group) {
		memset(group, 0, bytes);
		group->count = frames;
		instance = (GINSTANCE *)gx_Alloc(sizeof(GINSTANCE));
		if (instance) {
			memset(instance, 0, sizeof(GINSTANCE));
			instance->frames = frames;
			instance->signature = SHAPE_INSTANCE_SIGNATURE;
			instance->size = sizeof(GINSTANCE);
			instance->framenum = 0;
			instance->gstream = stream;
			instance->gref = group;
			*out = instance;
			ok = 1;
		}
	}
	return ok;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
