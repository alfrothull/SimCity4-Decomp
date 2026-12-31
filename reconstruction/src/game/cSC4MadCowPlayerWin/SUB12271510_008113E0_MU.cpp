// The cinematic window's paint handler: advances the movie to the current time, blits the due overlay
// entries and draws the current frame.
#include <queue>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cRZTimer.h"
#include "cIGZBuffer.h"
#include "cIGZGraphicSystem2.h"
#include "cIGZWin.h"
#include "cIGZWinMgr.h"

// an entry of the queue of commands to send at a given frame; earliest frame on top
struct sTimedCommand_008113E0
{
	uint32_t frame;
	uint32_t target;
	uint32_t command;
};
inline bool operator>(const sTimedCommand_008113E0 &a, const sTimedCommand_008113E0 &b) { return a.frame > b.frame; }

class cSC4MadCowPlayerWin_008113E0 : public cIGZWin
{
public:
	bool GZPaint();                                              // slot +0x160
	bool PlayNextMovie_008113E0();                                        // 0x00811290
	bool PlayTo_008113E0(int frame);                                      // 0x00811130

private:
	cIGZWinMgr *windowManager;                                   // +0x04
	char pad_0x08[0x14 - 8];
	cRZRect area;                                                // +0x14
	char pad_0x24[0xe0 - 0x24];
	cRZTimer timer;                                              // +0xe0
	char pad_0xf8[0x120 - 0xf8];
	cIGZUnknown *stream;                                         // +0x120
	char pad_0x124[0x168 - 0x124];
	unsigned __int64 frameTime;                                         // +0x168
	uint32_t frameCount;                                         // +0x170
	bool paused;                                                 // +0x174
	char pad_0x175[0x180 - 0x175];
	std::priority_queue<sTimedCommand_008113E0, std::vector<sTimedCommand_008113E0>, std::greater<sTimedCommand_008113E0> > commands;   // +0x180
	char pad_0x190[0x1f0 - 0x190];
	cIGZGraphicSystem2 *graphicSystem;                                // +0x1f0
	cIGZBuffer *surface;                                         // +0x1f4
};

#pragma code_seg(".text$008113E0")
bool cSC4MadCowPlayerWin_008113E0::GZPaint()
{
	if (!paused)
	{
		if (!stream)
			PlayNextMovie_008113E0();
		else
		{
			unsigned __int64 elapsed;
			timer.GetElapsedTime(&elapsed);
			PlayTo_008113E0((int)(elapsed / frameTime));
			while (!commands.empty() && frameCount >= commands.top().frame)
			{
				windowManager->PostMessageToTarget(reinterpret_cast<cIGZWin *>(commands.top().target), commands.top().command, 0, 0, 0);
				commands.pop();
			}
		}
		if (graphicSystem && surface)
		{
			graphicSystem->RenderBufferToScreen(surface, *surface->GetBufferArea(), area);   // GetBufferArea() has no arguments (0x006046D0, 0x007B67A0)
			graphicSystem->LazyFlush();
		}
		InvalidateSelf();
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// improves: 008113E0
// submitted: noratheexplora; model Claude Opus 5.6
