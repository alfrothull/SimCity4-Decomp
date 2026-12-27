// flags: icl
#include <string.h>
#pragma code_seg(".text$00A2B9F0")
int lib_A2B9F0(const char *s, int len)
{
	int i;
	if (s[0] == 'm' && s[1] == 'm' && s[2] >= '0' && s[2] <= '9')
		return 1;
	if (len == 0 || len > 4) {
		int count = len;
		if (count == 0)
			count = strlen(s) - 3;
		for (i = 0; i < count; i++) {
			if (s[0] == '_' && s[1] == 'm' && s[2] == 'm' && s[3] >= '0' && s[3] <= '9')
				return 1;
			s++;
		}
	}
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
