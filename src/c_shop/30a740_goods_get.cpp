// Recovered from c_shop.cpp: goods_get at 0x30a740, 924 bytes.
// classSHOP::goods_get: buy selected goods, pay, rebuild goods list

#ifndef RECOVERED_GOODS_GET_CPP
#define RECOVERED_GOODS_GET_CPP

class classSCENARIO {
public:
    unsigned int mMoney[3];
    unsigned char item_check(unsigned char, unsigned int);
    unsigned char item_add(unsigned char, unsigned int, unsigned char);
};

class classMESSAGE {
public:
    int queue(short, unsigned char, unsigned int);
};

struct SHOP_GOODS {
    unsigned char mId;
    signed char mType;
    short mPrice;
};

struct SHOP_INFO {
    SHOP_GOODS *mpGoods;
    unsigned char _pad_4[8];
    short mMess_no;             // +0xc
    unsigned char _pad_e[10];
};

class classSHOP {
public:
    unsigned char _pad_0[4];
    SHOP_GOODS mGoods[16];      // +0x4
    unsigned char _pad_44[0x53 - 0x44];
    unsigned char mGoods_num;   // +0x53
    unsigned char mSel_no;      // +0x54
    unsigned char mShop_id;     // +0x55
    int goods_get(unsigned char shop_id);
};

extern classSCENARIO DAT_00551c00;
extern classMESSAGE DAT_004f0830;
extern SHOP_INFO DAT_00469a40[];
extern unsigned short DAT_004be338;
extern unsigned char DAT_0055140f;

static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

static inline unsigned char item_mode(void)
{
    return pl_kind_is_main() ? (unsigned char)0
                             : (((DAT_004be338 >> 4) & 0xf) == 1 ? (unsigned char)1
                                                                 : (unsigned char)2);
}

int classSHOP::goods_get(unsigned char shop_id)
{
    int ret;
    SHOP_GOODS *pList;
    unsigned char num;
    unsigned int *pMoney;
    int price;

    ret = 0;
    if (mSel_no < mGoods_num) {
        if (DAT_00551c00.mMoney[item_mode()] >= mGoods[mSel_no].mPrice) {
            if (DAT_00551c00.item_check(item_mode(), mGoods[mSel_no].mId) == 0) {
                DAT_00551c00.item_add(item_mode(), mGoods[mSel_no].mId, 1);
                price = mGoods[mSel_no].mPrice;
                pMoney = &DAT_00551c00.mMoney[item_mode()];
                if (*pMoney >= price) {
                    *pMoney -= price;
                } else {
                    *pMoney = 0;
                }
                ret = 1;
                pList = DAT_00469a40[shop_id].mpGoods;
                num = 0;
                while (pList->mId != 255) {
                    if (DAT_00551c00.item_check(item_mode(), pList->mId) == 0) {
                        mGoods[num].mId = pList->mId;
                        mGoods[num].mType = pList->mType;
                        mGoods[num].mPrice = pList->mPrice;
                        num++;
                        if (num >= 16) break;
                    }
                    pList++;
                }
                mGoods_num = num;
                if (mSel_no >= mGoods_num) {
                    if (mGoods_num > 0) {
                        mSel_no = mGoods_num - 1;
                    } else {
                        mSel_no = 0;
                    }
                }
            }
        } else {
            DAT_004f0830.queue(DAT_00469a40[mShop_id].mMess_no, DAT_0055140f ? 4 : 1, 0);
        }
    }
    return ret;
}

#endif
