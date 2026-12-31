// cSC4TrafficAutomaton_00551DE0::Write: the automaton's own state, the current path tile and the queued route steps.
#include <deque>
#include "cIGZOStream.h"
#include "gzcom.h"

bool WriteObject_00551DE0(cIGZOStream *stream, cIGZUnknown *object);   // 0x005d99a0

struct tRouteStep_00551DE0
{
	unsigned char x;
	unsigned char z;
	unsigned char edge;
};
class cSC4Automaton_00551DE0
{
public:
	bool Write(cIGZOStream *stream);                // 0x0050ac00
};
class cSC4TrafficAutomaton_00551DE0 : public cSC4Automaton_00551DE0
{
public:
	bool Write(cIGZOStream *stream);
	char pad_0x000[0xa8];
	cIGZUnknown *field_0x0a8;
	char pad_0x0ac[0x1dc - 0xac];
	unsigned long field_0x1dc;
	unsigned char field_0x1e0;
	char pad_0x1e1[3];
	cIGZUnknown *occupant;                          // +0x1e4
	int field_0x1e8;
	unsigned long pathId;                           // +0x1ec
	int field_0x1f0;
	unsigned long segment;                          // +0x1f4
	char pad_0x1f8[0x224 - 0x1f8];
	std::deque<tRouteStep_00551DE0> route;                   // +0x224
};
#pragma code_seg(".text$00551DE0")
bool cSC4TrafficAutomaton_00551DE0::Write(cIGZOStream *stream)
{
	stream->SetUint16(2);
	bool ok = cSC4Automaton_00551DE0::Write(stream);
	if (ok)
	{
		WriteObject_00551DE0(stream, field_0x0a8);
		stream->SetUint32(field_0x1dc);
		stream->SetUint8(field_0x1e0);
		WriteObject_00551DE0(stream, occupant);
		stream->SetUint32(pathId);
		stream->SetUint32(segment);
		stream->SetUint32(route.size());
		for (std::deque<tRouteStep_00551DE0>::iterator it = route.begin(); it != route.end(); ++it)
		{
			stream->SetUint8(it->x);
			stream->SetUint8(it->z);
			stream->SetUint8(it->edge);
		}
	}
	return ok;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
