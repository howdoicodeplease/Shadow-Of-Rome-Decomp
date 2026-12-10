// Recovered from c_shop.cpp: goods_num_get at 0x30aae0, 276 bytes.
// small thread: goods_num_get

#ifndef RECOVERED_GOODS_NUM_GET_CPP
#define RECOVERED_GOODS_NUM_GET_CPP

// classSHOP::goods_num_get  0x30aae0  (276 bytes)  from c_shop.cpp
// Fills the shop's goods list from the shop's item table, skipping items
// the player already owns, up to 16 entries. Returns how many were listed.

struct _SHOP_ITEM_TBL {
    unsigned char mId;      // +0x0
    signed char mNum;       // +0x1
    short mPrice;           // +0x2
};

struct SHOP_TBL {
    _SHOP_ITEM_TBL *pTbl;   // +0x0
    unsigned char _pad_4[0x18 - 0x4];
};

struct SHOP_GOODS {
    unsigned char mId;      // +0x0
    signed char mNum;       // +0x1
    short mPrice;           // +0x2
};

class classSCENARIO {
public:
    unsigned char item_check(unsigned char lv, unsigned int no);
};

class classSHOP {
public:
    unsigned char _pad_0[4];
    SHOP_GOODS mGoods[16]; // +0x4
    unsigned char goods_num_get(unsigned char shop_id);
};

extern SHOP_TBL DAT_00469a40[];
extern classSCENARIO DAT_00551c00;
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

unsigned char classSHOP::goods_num_get(unsigned char shop_id)
{
    _SHOP_ITEM_TBL *pTbl;
    unsigned char goods_num;

    pTbl = DAT_00469a40[shop_id].pTbl;
    goods_num = 0;
    while (pTbl->mId != 0xff) {
        if (DAT_00551c00.item_check(pl_item_lv(), pTbl->mId) == 0) {
            mGoods[goods_num].mId = pTbl->mId;
            mGoods[goods_num].mNum = pTbl->mNum;
            mGoods[goods_num].mPrice = pTbl->mPrice;
            goods_num++;
            if (goods_num >= 16)
                break;
        }
        pTbl++;
    }
    return goods_num;
}

#endif
