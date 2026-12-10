// Recovered from c_shop.cpp: init at 0x30b6b0, 424 bytes.
// classSHOP::init: pl_item_lv inline, item_check(...) == 0 keeps the andi

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// classSHOP::init (0x30b6b0): opens the shop for the current stage: shows
// the player's money and lists (at most 16) items from the stage's shop
// table that the player does not own yet.

struct SHOP_ITEM {
    unsigned char mId;
    signed char mNum;
    short mPrice;
};

struct SHOP_TBL {
    SHOP_ITEM *mpItem;
    unsigned char _pad_4[20];
};

class classSCENARIO {
public:
    int mMoney[3];

    unsigned char item_check(unsigned char, unsigned int);
};

class classSHOP {
public:
    unsigned char _pad_0[4];
    SHOP_ITEM mItem[16];                // +0x04
    unsigned char _pad_44[0x4e - 0x44];
    short mMoney;                       // +0x4e
    unsigned char mRno0;                // +0x50
    unsigned char mRno1;                // +0x51
    unsigned char mCursor;              // +0x52
    unsigned char mItem_num;            // +0x53
    unsigned char mTop;                 // +0x54
    unsigned char mStage;               // +0x55

    void init();
};

extern classSCENARIO DAT_00551c00;
extern SHOP_TBL DAT_00469a40[];
extern unsigned char DAT_004be2fe;
extern unsigned short DAT_004be338;

// The player character kind is bits 4..7 of the save word.
static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

// The item level is 0 for the two main characters, 1 for kind 1 and 2 otherwise.
static inline unsigned char pl_item_lv(void)
{
    return pl_kind_is_main() ? (unsigned char)0
                             : (((DAT_004be338 >> 4) & 0xf) == 1 ? (unsigned char)1
                                                                 : (unsigned char)2);
}

void classSHOP::init()
{
    SHOP_ITEM *pItem;
    unsigned char num;

    mRno0 = 0;
    mRno1 = 0;
    mCursor = 0;
    mStage = DAT_004be2fe;
    mTop = 0;
    mMoney = DAT_00551c00.mMoney[pl_item_lv()];
    pItem = DAT_00469a40[mStage].mpItem;
    num = 0;
    while (pItem->mId != 255) {
        if (DAT_00551c00.item_check(pl_item_lv(), pItem->mId) == 0) {
            mItem[num].mId = pItem->mId;
            mItem[num].mNum = pItem->mNum;
            mItem[num].mPrice = pItem->mPrice;
            num++;
            if (num >= 16) {
                break;
            }
        }
        pItem++;
    }
    mItem_num = num;
}

#endif
