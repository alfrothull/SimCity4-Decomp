#include <vector>

class cISCPropertyHolder_006937B0;

struct SC4Percentage_006937B0
{
    float value;
    void SetPercent(float pct) { value = pct * 0.01f; }
};

struct BudgetItem_006937B0
{
    unsigned int id;
    unsigned int purpose;
    unsigned int department;
    unsigned int pad_0x0C;
    __int64 amount;
    unsigned int index;
    SC4Percentage_006937B0 percentage;
};

typedef std::vector<unsigned int> tUintVector_006937B0;
typedef std::vector<__int64> tInt64Vector_006937B0;
typedef std::vector<float> tFloatVector_006937B0;

class cSCPropertyHelp_006937B0
{
public:
    static bool GetPropertyValue(const cISCPropertyHolder_006937B0 *holder, unsigned int id, tUintVector_006937B0 &out);
    static bool GetPropertyValue(const cISCPropertyHolder_006937B0 *holder, unsigned int id, tFloatVector_006937B0 &out);
    static bool GetPropertyValue(const cISCPropertyHolder_006937B0 *holder, unsigned int id, tInt64Vector_006937B0 &out);
};

typedef std::vector<BudgetItem_006937B0> tBudgetItems_006937B0;
class cSC4BudgetSimulator_006937B0
{
public:
    virtual bool GetBudgetItemInfo(cISCPropertyHolder_006937B0 *holder, tBudgetItems_006937B0 &items);
};

// the element of a property array, or a default when the array is too short
template <class T> inline T ElementOr_006937B0(const std::vector<T> &values, unsigned int i, T defaultValue)
{
    return i < values.size() ? values[i] : defaultValue;
}

#pragma code_seg(".text$006937B0")
bool cSC4BudgetSimulator_006937B0::GetBudgetItemInfo(cISCPropertyHolder_006937B0 *holder, tBudgetItems_006937B0 &items)
{
    tUintVector_006937B0 ids;
    tUintVector_006937B0 purposes;
    tUintVector_006937B0 departments;
    tInt64Vector_006937B0 amounts;
    tFloatVector_006937B0 percentages;
    if (!cSCPropertyHelp_006937B0::GetPropertyValue(holder, 0xea54d283, ids))
        return false;
    cSCPropertyHelp_006937B0::GetPropertyValue(holder, 0xea54d284, purposes);
    cSCPropertyHelp_006937B0::GetPropertyValue(holder, 0xea54d285, departments);
    cSCPropertyHelp_006937B0::GetPropertyValue(holder, 0xea54d286, amounts);
    cSCPropertyHelp_006937B0::GetPropertyValue(holder, 0xea54d287, percentages);
    int count = ids.size();
    if (count == 0)
        return false;
    items.clear();
    items.resize(count);
    for (int i = 0; i < count; ++i) {
        items[i].id = ids[i];
        items[i].purpose = ElementOr_006937B0(purposes, i, 0u);
        items[i].department = ElementOr_006937B0(departments, i, 0u);
        items[i].amount = ElementOr_006937B0(amounts, i, (__int64)0);
        items[i].index = i;
        items[i].percentage.SetPercent(ElementOr_006937B0(percentages, i, 100.0f));
    }
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
