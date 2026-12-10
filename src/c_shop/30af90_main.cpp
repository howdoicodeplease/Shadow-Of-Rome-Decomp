// Recovered from c_shop.cpp: main at 0x30af90, 1824 bytes.
// clean C

#ifndef RECOVERED_MAIN_CPP
#define RECOVERED_MAIN_CPP

// Recovered from c_shop.cpp: classSHOP::main at 0x30af90, 1824 bytes.
// The shop menu: opens the goods list, moves the cursor, buys the selected
// goods or leaves, with the shopkeeper's lines queued for each outcome. Then
// counts the shown money down to the real amount. Returns -1 when the shop
// is over.

#ifndef RECOVERED_SHOP_MAIN_CPP
#define RECOVERED_SHOP_MAIN_CPP

class classSCENARIO {
public:
    unsigned int mMoney[3];
};

class classMESSAGE {
public:
    int queue(short, unsigned char, unsigned int);
};

class classPAD {
public:
    int input_data(int, unsigned int, unsigned int, int, int, int, unsigned char, unsigned int);
};

struct SHOP_GOODS {
    unsigned char mId;
    signed char mType;
    short mPrice;
};

struct SHOP_INFO {
    SHOP_GOODS *mpGoods;
    unsigned char _pad_4[4];
    short mMess_no[7];          // +0x8
    unsigned char _pad_16[2];
};

class classSHOP {
public:
    unsigned char _pad_0[76];
    short mTimer;               // +0x4c
    short mGold_tmp;            // +0x4e
    unsigned char mSub_rno0;    // +0x50
    unsigned char mSub_rno1;    // +0x51
    unsigned char mFlag;        // +0x52
    unsigned char mGoods_num;   // +0x53
    unsigned char mSel_no;      // +0x54
    unsigned char mShop_id;     // +0x55
    int goods_get(unsigned char shop_id);
    unsigned char total_goods_num_get(void);
    int main(void);
};

extern classSCENARIO DAT_00551c00;
extern classMESSAGE DAT_004f0830;
extern classPAD DAT_004bc400;
extern unsigned int DAT_004bd31c;
extern SHOP_INFO DAT_00469a40[];
extern unsigned short DAT_004be338;
extern unsigned char DAT_0055140f;
extern short DAT_004f5742;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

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

static inline int pad_cancel(void)
{
    int ret = 0;

    if (DAT_004bd31c & 2) {
        ret = -1;
    }
    return ret;
}

#define MESS_FLAG (DAT_0055140f ? 4 : 1)

int classSHOP::main(void)
{
    int ret = 0;
    unsigned char sel_new;
    unsigned char total_num;
    unsigned int trg = DAT_004bd31c;

    switch (mSub_rno0) {
    case 0:
        if (mGoods_num == 0) {
            mSub_rno0 = 3;
            se_call(0x5000400, (unsigned int)this, 0, 0, 0, 0);
        } else {
            mSub_rno0++;
            mFlag |= 1;
            se_call(0x7000400, (unsigned int)this, 0, 0, 0, 0);
        }
        break;
    case 1:
        sel_new = DAT_004bc400.input_data(mSel_no, 16, 32, mGoods_num - 1, 0, 1, 0, 0);
        if (mSel_no != sel_new) {
            se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
            mSel_no = sel_new;
        }
        if (trg & 1) {
            if (goods_get(mShop_id) == 1) {
                se_call(0xa000400, (unsigned int)this, 0, 0, 0, 0);
                mFlag |= 2;
                DAT_004f0830.queue(DAT_00469a40[mShop_id].mMess_no[1], MESS_FLAG, 0);
                total_num = total_goods_num_get();
                if (mGoods_num == 0) {
                    mSub_rno0 = 4;
                    DAT_004f0830.queue(DAT_00469a40[mShop_id].mMess_no[5], MESS_FLAG, 0);
                    DAT_004f0830.queue(DAT_00469a40[mShop_id].mMess_no[4], MESS_FLAG, 0);
                } else {
                    mSub_rno0 = 2;
                }
                if (total_num == 5 || total_num == 10 || total_num == 20 || total_num == 30) {
                    DAT_004f0830.queue(DAT_00469a40[mShop_id].mMess_no[6], MESS_FLAG, 0);
                }
            } else {
                se_call(0x5000400, (unsigned int)this, 0, 0, 0, 0);
                mSub_rno0 = 2;
                DAT_004f0830.queue(DAT_00469a40[mShop_id].mMess_no[2], MESS_FLAG, 0);
            }
        } else if (pad_cancel()) {
            mSub_rno0 = 4;
            if (!(mFlag & 2)) {
                DAT_004f0830.queue(DAT_00469a40[mShop_id].mMess_no[3], MESS_FLAG, 0);
            } else {
                DAT_004f0830.queue(DAT_00469a40[mShop_id].mMess_no[4], MESS_FLAG, 0);
            }
        }
        break;
    case 2:
        if (DAT_004f5742 == 0) {
            mSub_rno0 = 1;
        }
        break;
    case 3:
        switch (mSub_rno1) {
        case 0:
            mSub_rno1++;
            mTimer = 10;
            break;
        case 1:
            if (--mTimer <= 0) {
                mSub_rno0 = 4;
                mSub_rno1 = 0;
                DAT_004f0830.queue(DAT_00469a40[mShop_id].mMess_no[0], MESS_FLAG, 0);
            }
            break;
        }
        break;
    case 4:
        if (DAT_004f5742 == 0) {
            ret = -1;
        }
        break;
    }
    if (mGold_tmp > DAT_00551c00.mMoney[item_mode()]) {
        mGold_tmp -= (short)(((mGold_tmp - DAT_00551c00.mMoney[item_mode()]) >> 4) + 1);
        se_call(0x14000400, (unsigned int)this, 0, 0, 0, 0);
    }
    if (mGold_tmp < DAT_00551c00.mMoney[item_mode()]) {
        mGold_tmp = DAT_00551c00.mMoney[item_mode()];
    }
    return ret;
}

#endif

#endif
