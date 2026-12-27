// The OpenGL driver (GLDriver.h model, names inferred).
#include "GLDriver.h"

namespace nSGLGL
{
#pragma code_seg(".text$0087EB70")
// splits the space-separated GL extension string into the extensions list
void cGDriver::ParseExtensions()
{
	extensions.clear();
	const char *list = reinterpret_cast<const char *>(glGetString(GL_EXTENSIONS));
	if (list)
	{
		std::string unused;  // the original constructs and destroys an empty string here
		const char *end = list + strlen(list);
		while (list < end)
		{
			size_t length = strcspn(list, " ");
			extensions.push_back(std::string(list, length));
			list += length + 1;
		}
	}
}

}  // namespace nSGLGL
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
