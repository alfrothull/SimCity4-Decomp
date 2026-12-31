#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "cS3DVector3.h"

class cIGZExceptionBase
{
public:
	cIGZExceptionBase(const cIGZExceptionBase &other);   // 0x00596740
	virtual void vfn_0x00();
};
namespace nSCRes
{
class cParseError : public cIGZExceptionBase   // vtable 0x00AA0328
{
public:
	cParseError(const char *format, ...);     // 0x0067A250
	cParseError(const cParseError &other);    // 0x0059BD70
	~cParseError();                           // 0x005998C0
	int code;            // 0x04
	cRZString message;   // 0x08
};
}
using nSCRes::cParseError;

extern const std::string kCommentMark;                          // 0x00B479D8
extern const std::string kBlanks;                               // 0x00B479E4
extern const std::string kQuotes;                               // 0x00B479F0
extern const std::string kOpenBrackets;                         // 0x00B479FC
extern const std::string kCloseBrackets;                        // 0x00B47A08
extern const cRZString kWordEnds;                               // 0x00B47A38
extern const cRZString kSeparators;                             // 0x00B47A4C

// 0x0067B3B0 (near miss, not matched yet): its body is visible here because the original compiler saw it, the caller
// keeps the vector's pointers in registers after the call. inline only so that this file does not define it.
// splits a line into words; a bracketed or quoted part is one word without its delimiters
inline int SplitWords(std::vector<cRZString> &words, const cRZString &line)
{
	int pos = 0;
	uint32_t end = line.find(kCommentMark);
	words.clear();
	while (pos < end)
	{
		pos = line.find_first_not_of(kBlanks, pos);
		uint32_t start = pos;
		if (start >= end)
			break;
		words.push_back("");
		uint32_t bracket = kOpenBrackets.find(line[pos]);
		if (bracket < end)
		{
			char open = line[pos];
			char close = kCloseBrackets[bracket];
			uint32_t closeAt = pos;
			uint32_t openAt = pos;
			do
			{
				closeAt = line.find(close, closeAt + 1);
				openAt = line.find(open, openAt + 1);
				if (closeAt >= end)
					throw cParseError("Missing end bracket");
			} while (openAt < closeAt);
			words.back().assign(line, pos + 1, closeAt - pos - 1);
			pos = closeAt + 1;
		}
		else
		{
			for (;;)
			{
				uint32_t wordEnd = line.find_first_of(kWordEnds, start);
				pos = wordEnd;
				words.back().assign(line, start, wordEnd - start);
				if (wordEnd >= end)
					return words.size();
				if (kSeparators.find(line[wordEnd]) < end)
					break;
				if (kQuotes.find(line[wordEnd]) < end)
				{
					uint32_t quoteEnd = line.find(line[wordEnd], wordEnd + 1);
					pos = quoteEnd;
					if (quoteEnd >= end)
						throw cParseError("Missing end quote");
					words.back().assign(line, wordEnd + 1, quoteEnd - wordEnd - 1);
				}
				start = pos + 1;
			}
		}
	}
	return words.size();
}
// one number held in a class of its own: the binary copies the default through an integer register into a local that
// has a stack slot although only its copies are read; a plain float does neither
struct cCoordinate
{
	float value;
	operator float() const { return value; }
};
extern const cCoordinate kUnsetCoordinate;                  // 0x00B479B0 (never written in the binary: 0)
float ArgumentToFloat(const cRZString &argument);           // 0x0067BBA0

#pragma code_seg(".text$0067C060")
// up to three numbers; a missing one keeps the default
cS3DVector3 ArgumentToVector3(const cRZString &argument)
{
	std::vector<cRZString> words;
	SplitWords(words, argument);
	if (words.size() > 3)
		throw cParseError("Too many components for a Vector3");
	cCoordinate unset = kUnsetCoordinate;
	cS3DVector3 result(unset, unset, unset);
	if (!words.empty())
		result.x = ArgumentToFloat(words[0]);
	if (words.size() > 1)
		result.y = ArgumentToFloat(words[1]);
	if (words.size() > 2)
		result.z = ArgumentToFloat(words[2]);
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
