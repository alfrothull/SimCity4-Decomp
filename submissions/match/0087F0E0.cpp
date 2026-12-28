// cGDriver (OpenGL): the window hook sets the class, style and size of the driver's window before it is created.
#include "GLDriver.h"

#pragma optimize("a", on)   // no aliasing: the original keeps the load of cs.style apart from its store
namespace nSGLGL
{
#pragma code_seg(".text$0087F0E0")
BOOL cGDriver::PreCreateWindow(CREATESTRUCTA &cs)
{
	cs.lpszClass = gWindowClassName;
	cs.style |= WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_SYSMENU;
	cs.cx = 800;
	cs.cy = 600;
	gCreatingDriver = this;
	return TRUE;
}
#pragma code_seg()
}
#pragma optimize("", on)
// submitted: alfrothull; model Claude Opus 5.6
