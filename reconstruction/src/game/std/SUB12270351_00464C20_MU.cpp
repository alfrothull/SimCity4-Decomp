extern "C" void* __cdecl memmove(void* dst, const void* src, unsigned int count);

// Empty tag types of the STL; passed by const reference to select an overload.
struct TrueTypeTag_00464C20 {};
struct RandomAccessTag_00464C20 {};

double* UninitializedCopy_00464C20(double* first, double* last, double* result, const TrueTypeTag_00464C20& isPod);
double* UninitializedFillN_00464C20(double* first, unsigned count, const double& value);
double* CopyRange_00464C20(double* first, double* last, double* result, const RandomAccessTag_00464C20& category);

inline RandomAccessTag_00464C20 IteratorCategory_00464C20(const double*) { return RandomAccessTag_00464C20(); }

inline double* CopyBackward_00464C20(double* first, double* last, double* resultEnd)
{
    const int bytes = (char*)last - (char*)first;
    if (bytes > 0)
        memmove((char*)resultEnd - bytes, first, bytes);
    return resultEnd;
}

// std::vector<double>. Written as its own class because the original calls the
// copy and fill helpers, which the header's instantiation expands.
class DoubleVector_00464C20
{
public:
    void _M_insert_overflow(double* position, const double& value, const TrueTypeTag_00464C20& isPod, unsigned count, bool atEnd);
    void _M_fill_insert(double* position, unsigned count, const double& value);

    double* mpBegin;
    double* mpEnd;
    double* mpCapacity;
};

#pragma code_seg(".text$00464C20")
void DoubleVector_00464C20::_M_fill_insert(double* position, unsigned count, const double& value)
{
    if (count != 0) {
        if ((unsigned)(mpCapacity - mpEnd) >= count) {
            double valueCopy = value;
            const unsigned elementsAfter = mpEnd - position;
            double* oldEnd = mpEnd;
            if (elementsAfter > count) {
                UninitializedCopy_00464C20(mpEnd - count, mpEnd, mpEnd, TrueTypeTag_00464C20());
                mpEnd += count;
                CopyBackward_00464C20(position, oldEnd - count, oldEnd);
                for (double* p = position; p != position + count; ++p)
                    *p = valueCopy;
            } else {
                UninitializedFillN_00464C20(mpEnd, count - elementsAfter, valueCopy);
                mpEnd += count - elementsAfter;
                CopyRange_00464C20(position, oldEnd, mpEnd, IteratorCategory_00464C20(position));
                mpEnd += elementsAfter;
                for (double* p = position; p != oldEnd; ++p)
                    *p = valueCopy;
            }
        } else
            _M_insert_overflow(position, value, TrueTypeTag_00464C20(), count, false);
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
