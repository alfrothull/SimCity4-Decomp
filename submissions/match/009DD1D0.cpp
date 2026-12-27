// flags: eh
// STLport's helper that throws std::length_error. The containers call it so that the throw is not inlined
// into them. (STLport 4.5.3/4.6.0, src/dll_main.cpp.)
// The library's own objects keep STLport's stock allocator setting, not the one of the game's code
// (reconstruction/include/stl/_site_config.h): with that one the string temporary has no allocator
// to destroy and the exception tables lose a state.
#include <stl/_config.h>
#undef _STLP_USE_NEWALLOC
#include <string>
#include <stdexcept>

// std::string whose constructor is the copy at 0x00408000. It needs a name of its own because the project
// already binds std::string's constructor to another copy, 0x00934104.
struct LibraryString : std::string
{
    LibraryString(const char* text, const std::allocator<char>& alloc = std::allocator<char>());
};

#pragma code_seg(".text$009DD1D0")
// As in the library source, and never turned on again: it must also hold at the end of the file, where the
// inline functions are compiled, or the allocator temporary's constructor is called instead of expanded in
// the helper and an exception state is lost.
#pragma optimize("g", off)
void __cdecl std::__stl_throw_length_error(const char* message)
{
    throw std::length_error(LibraryString(message));
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
