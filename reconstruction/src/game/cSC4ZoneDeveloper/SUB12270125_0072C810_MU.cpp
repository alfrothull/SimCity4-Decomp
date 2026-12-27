#include <list>
class cISC4Lot_0072C810;
struct tLotList_0072C810 {
    std::list<cISC4Lot_0072C810*> lots;                       // +0x00
    int field_0x04;
    int lotCount;                                    // +0x08
};
class cSC4LotSafeIterator_0072C810 {
public:
    std::list<cISC4Lot_0072C810*>::iterator current;          // +0x00
    tLotList_0072C810* list;                                  // +0x04
    void InsertLotAtSafeIterator(cISC4Lot_0072C810* const& lot);
};
#pragma code_seg(".text$0072C810")
void cSC4LotSafeIterator_0072C810::InsertLotAtSafeIterator(cISC4Lot_0072C810* const& lot)
{
    if (list) {
        if (current == list->lots.end())
            list->lots.push_back(lot);
        else {
            std::list<cISC4Lot_0072C810*>::iterator next = current--;
            list->lots.insert(++next, lot);
        }
        ++list->lotCount;
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
