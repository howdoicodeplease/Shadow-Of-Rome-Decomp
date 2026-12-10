#ifndef RECOVERED_C_SCENARIO_ITEM_SUB_CPP
#define RECOVERED_C_SCENARIO_ITEM_SUB_CPP

// Recovered from c_scenario.cpp: classSCENARIO::item_sub at 0x219da0, 132 bytes.
// DWARF gives int mGold[4] at offset 0 and unsigned char mItem[4][256] at
// offset 16, so the function is member-array code, not raw pointer arithmetic.
// Keeping the member form is what makes MWCC reuse the masked admn_id in t0
// across both branches and the shared return.  The gold compare is unsigned,
// and writing it as `>= ... subtract; else 0;` produces retail's branch layout
// (bnez to the zero store, subtract in the delay slot).

class classSCENARIO {
public:
    int mGold[4];
    unsigned char mItem[4][256];

    unsigned char item_sub(unsigned char admn_id, unsigned int no, unsigned char num);
};

unsigned char classSCENARIO::item_sub(unsigned char admn_id, unsigned int no, unsigned char num)
{
    int item_num;
    if (no == 1) {
        if ((unsigned int)mGold[admn_id] >= num)
            mGold[admn_id] = mGold[admn_id] - num;
        else
            mGold[admn_id] = 0;
    } else {
        item_num = mItem[admn_id][no] - num;
        if (item_num < 0)
            item_num = 0;
        mItem[admn_id][no] = item_num;
    }
    return mItem[admn_id][no];
}

#endif
