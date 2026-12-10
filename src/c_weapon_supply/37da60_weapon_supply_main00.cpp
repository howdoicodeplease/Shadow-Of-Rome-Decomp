// Recovered from c_weapon_supply.cpp: weapon_supply_main00 at 0x37da60, 252 bytes.
// Fable clean C

#ifndef RECOVERED_WEAPON_SUPPLY_MAIN00_CPP
#define RECOVERED_WEAPON_SUPPLY_MAIN00_CPP

// classWEAPON_SUPPLY::weapon_supply_main00 at 0x37da60 (c_weapon_supply.cpp).

struct WEAPON_SUPPLY_TBL {
    unsigned char _pad_0[0x24];
    short * mpFood_max;            // +0x24
    unsigned char _pad_28[0x40 - 0x28];
};

class classWEAPON_SUPPLY {
public:
    unsigned char _pad_0[7];
    unsigned char mRno1;           // +0x7
    unsigned char _pad_8[4];
    WEAPON_SUPPLY_TBL * mpTbl;     // +0xc
    unsigned char _pad_10[4];
    unsigned short mNo;            // +0x14
    short m16;                     // +0x16
    unsigned char _pad_18[4];
    short m1c;                     // +0x1c
    short m1e;                     // +0x1e
    short m20;                     // +0x20
    short m22;                     // +0x22
    unsigned char mFood_max[3];    // +0x24
    unsigned char _pad_27[0x40 - 0x27];
    int m40[8];                    // +0x40
    unsigned char _pad_60[2];
    short m62[4];                  // +0x62
    unsigned char m6a[4];          // +0x6a
    unsigned char m6e[4];          // +0x6e
    unsigned char m72[4];          // +0x72
    unsigned char m76[4];          // +0x76
    void weapon_supply_main00(void);
};

extern unsigned char DAT_004be304;

void classWEAPON_SUPPLY::weapon_supply_main00(void)
{
    WEAPON_SUPPLY_TBL * pWst;
    short * pSupply_food_max;
    int i;

    pWst = &mpTbl[mNo];
    mRno1++;
    m1c = m1e = m20 = m22 = 0;
    m16 = 0;
    if (pWst->mpFood_max) {
        pSupply_food_max = &pWst->mpFood_max[DAT_004be304 * 3];
        if (pSupply_food_max) {
            for (i = 0; i < 3; i++) {
                mFood_max[i] = *pSupply_food_max++;
            }
        }
    } else {
        mFood_max[0] = 0;
        mFood_max[1] = 0;
        mFood_max[2] = 0;
    }
    for (i = 0; i < 8; i++) {
        m40[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        m62[i] = 0;
        m6a[i] = 0;
        m6e[i] = 0;
        m72[i] = 0;
        m76[i] = 0;
    }
}

#endif
