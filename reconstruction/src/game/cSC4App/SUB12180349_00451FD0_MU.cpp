#include <string>
#include <vector>
#include "cRZString.h"
#include "cIGZLanguageManager.h"
// The game's STLport copies char* ranges with a __copy byte loop, not memmove.
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
#include "gzcom.h"

cIGZLanguageManager *RZGetLanguageManager_00451FD0();   // 0x00913D7A

bool RZDirectoryExists_00451FD0(const cRZString &path);   // 0x0091B312 (takes a wildcard pattern here)

class cSC4App_00451FD0
{
public:
	virtual void vfn_0x00_00451FD0();
	char pad_0x4[0x9c];
	cRZString dataDirectory;   // +0xa0
	void FindAndRegisterAllAvailableLanguages();
};

#pragma code_seg(".text$00451FD0")
void cSC4App_00451FD0::FindAndRegisterAllAvailableLanguages()
{
	cIGZLanguageManager *languageManager = RZGetLanguageManager_00451FD0();
	cRZString languagePath;
	cRZString pattern;
	cRZString directoryName;
	for (int language = 1; language < 0x2d; language++)
	{
		if (languageManager->GetLanguageDirectoryName(directoryName, language))
		{
			languagePath = cRZString(dataDirectory + directoryName + '\\');
			pattern = cRZString(languagePath + "*.str*");
			if (RZDirectoryExists_00451FD0(pattern))
				languageManager->AddAvailableLanguage(language);
			else
			{
				pattern = cRZString(languagePath + "*.dat");
				if (RZDirectoryExists_00451FD0(pattern))
					languageManager->AddAvailableLanguage(language);
			}
		}
	}
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
