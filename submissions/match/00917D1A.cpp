// flags: o1
// Splits a path from its end: parts[0] is the last component, parts[1] the one before it and so on. Each is copied with the
// separator behind it, only the one at the start of the path without it; a part that then has no separator at its end gets
// a backslash. *count is the number of parts there is room for, on return the number of parts; the last place takes all of
// the path that is left. False (and *count 0) for an empty path and for a part of which 255 or more characters are copied.
// As in the original, a path without a separator at its end loses its last character if its last component is not split off
// ("abc" gives "ab\"); a path of one such character has nothing left and gives false if there is room for two parts.
#include <string.h>

bool RZIsPathSeparator(char c);   // 0x005F8FE0

#pragma code_seg(".text$00917D1A")
bool RZSplitPath(const char *path, char (*parts)[260], int *count)
{
	int length = strlen(path);
	if (length > 0)
	{
		int partCount = 0;
		int partLength = length - 1;
		int end = partLength;
		int i = length - 1;
		if (RZIsPathSeparator(path[i]))
			i--;
		for (; i >= 0; i--)
		{
			if (*count <= partCount + 1)
				break;
			// codegen-only: the flag set in two steps; known only from the bytes
			bool atSeparator = true;
			if (!RZIsPathSeparator(path[i]))
				atSeparator = false;
			if (!atSeparator && i != 0)
				continue;
			if (atSeparator)
			{
				partLength -= i;
				strncpy(parts[partCount], path + i + 1, partLength);
				end = i;
			}
			else
			{
				strncpy(parts[partCount], path, end);
				end = 0;
			}
			if (partLength <= 0 || partLength >= 0xff)
				goto fail;
			if (RZIsPathSeparator(parts[partCount][partLength - 1]))
				parts[partCount][partLength] = 0;
			else
			{
				parts[partCount][partLength] = '\\';
				parts[partCount][partLength + 1] = 0;
			}
			partCount++;
			partLength = end;
		}
		if (partLength > 0 && *count > partCount)
		{
			if (partLength >= 0xff)
				goto fail;
			strncpy(parts[partCount], path, end);
			if (RZIsPathSeparator(parts[partCount][end - 1]))
				parts[partCount][end] = 0;
			else
			{
				parts[partCount][end] = '\\';
				parts[partCount][end + 1] = 0;
			}
			partCount++;
		}
		*count = partCount;
		return true;
	}
fail:
	*count = 0;
	return false;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
