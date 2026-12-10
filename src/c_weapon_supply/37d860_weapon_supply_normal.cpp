// Recovered from c_weapon_supply.cpp: weapon_supply_normal at 0x37d860, 508 bytes.
// inline_miner clean C

#ifndef RECOVERED_WEAPON_SUPPLY_NORMAL_CPP
#define RECOVERED_WEAPON_SUPPLY_NORMAL_CPP

// classWEAPON_SUPPLY::weapon_supply_normal at 0x37d860 (c_weapon_supply.cpp).
// After the wait timer, checks the table's limit on weapons in play and the
// table's own condition (type 0: always, 1: weapons in play up to a limit,
// 2: fewer than the stock count, 8: a check function), then starts a supply
// (status 2) of the table's weapon.

struct WEAPON_SUPPLY_TBL {
    int mSet_weapon_max;            // +0x0
    int mWeapon;                    // +0x4
    int mType;                      // +0x8
    int mParam;                     // +0xc
    unsigned char _pad_10[0x18 - 0x10];
    void *mpData;                   // +0x18
    unsigned char _pad_1c[0x40 - 0x1c];
};

class classWEAPON_SUPPLY {
public:
    unsigned short m0;              // +0x0
    unsigned char _pad_2[5];
    unsigned char m7;               // +0x7
    unsigned char _pad_8[4];
    WEAPON_SUPPLY_TBL *mpTbl;       // +0xc
    int mWeapon;                    // +0x10
    unsigned short mWep_supply_no;  // +0x14
    unsigned char _pad_16[2];
    unsigned short mWep_num;        // +0x18
    unsigned short mStock;          // +0x1a
    unsigned short mTimer0;         // +0x1c
    short m1e;                      // +0x1e
    void weapon_supply_normal(void);
};

static inline int weapon_max_calc(classWEAPON_SUPPLY *pWs, int max)
{
    switch (max & 0xff000000) {
    case 0x80000000:
        max = pWs->m0 + (max & 0xffffff);
        break;
    case 0x81000000:
        max = pWs->m0 - (max & 0xffffff);
        max = max < 0 ? 0 : max;
        break;
    }
    return max;
}

void classWEAPON_SUPPLY::weapon_supply_normal(void)
{
    WEAPON_SUPPLY_TBL *pWst = &mpTbl[mWep_supply_no];

    if (mTimer0) {
        mTimer0--;
        return;
    }
    if (pWst->mType) {
        if (!(mWep_num < weapon_max_calc(this, pWst->mSet_weapon_max))) {
            return;
        }
    }
    if (!pWst->mpData) {
        return;
    }
    switch (pWst->mType) {
    case 0:
        m7 = 2;
        m1e = 0;
        mWeapon = pWst->mWeapon;
        break;
    case 1:
        if (weapon_max_calc(this, pWst->mParam) >= mWep_num) {
            m7 = 2;
            m1e = 0;
            mWeapon = pWst->mWeapon;
        }
        break;
    case 2:
        if (mWep_num < mStock) {
            m7 = 2;
            m1e = 0;
            mWeapon = pWst->mWeapon;
        }
        break;
    case 8:
        if (pWst->mParam) {
            if (((int (*)(void))pWst->mParam)()) {
                m7 = 2;
                m1e = 0;
                mWeapon = pWst->mWeapon;
            }
        }
        break;
    }
}

#endif
