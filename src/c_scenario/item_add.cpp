#ifndef RECOVERED_C_SCENARIO_ITEM_ADD_CPP
#define RECOVERED_C_SCENARIO_ITEM_ADD_CPP

// Recovered from c_scenario.cpp: classSCENARIO::item_add at 0x219e30, 252 bytes.
// Sibling of item_sub.  classSCENARIO holds int mGold[4] at 0 and
// unsigned char mItem[4][256] at 16; the cap comes from the global classITEM
// Item at 0x4bda00, whose 256 ITEM_ATTRIBUTE records are {Max_num, Attr}.
// 99999 = 0x1869f is the gold cap.  The table index is cast to unsigned char,
// which is what emits retail's `andi v1,a2,0xff` before the *8 stride.

class classITEM {
public:
    struct ITEM_ATTRIBUTE {
        unsigned int Max_num;
        unsigned int Attr;
    };
    ITEM_ATTRIBUTE mItemAttribute[256];
};

extern classITEM Item;

class classSCENARIO {
public:
    int mGold[4];
    unsigned char mItem[4][256];

    unsigned char item_add(unsigned char admn_id, unsigned int no, unsigned char num);
};

unsigned char classSCENARIO::item_add(unsigned char admn_id, unsigned int no, unsigned char num)
{
    int item_num;
    if (no == 3) {
        if ((unsigned int)mGold[admn_id] < 99999 - num)
            mGold[admn_id] = mGold[admn_id] + num;
        else
            mGold[admn_id] = 99999;
    } else if (no == 4) {
        if ((unsigned int)mGold[admn_id] < 99999 - num * 16)
            mGold[admn_id] = mGold[admn_id] + num * 16;
        else
            mGold[admn_id] = 99999;
    } else {
        item_num = mItem[admn_id][no] + num;
        if (item_num > Item.mItemAttribute[(unsigned char)no].Max_num)
            item_num = Item.mItemAttribute[(unsigned char)no].Max_num;
        mItem[admn_id][no] = item_num;
    }
    return mItem[admn_id][no];
}

#endif
