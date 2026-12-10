// Recovered from c_weapon_supply.cpp: weapon_supply_main at 0x37db60, 700 bytes.
// big10 clean C

#ifndef RECOVERED_WEAPON_SUPPLY_MAIN_CPP
#define RECOVERED_WEAPON_SUPPLY_MAIN_CPP

// classWEAPON_SUPPLY::weapon_supply_main  0x37db60  (700 bytes)
// from c_weapon_supply.cpp.  Per-frame weapon supply: counts the live
// weapons, keeps the player's health percentage, runs the supply step and
// forgets supplied weapons that have gone.

class classWORK_MAN;

struct WORK_LINK {
    WORK_LINK *mpNext;              // +0x0
    unsigned char *mpAttr;          // +0x4
};

class classPLAYER {
public:
    unsigned char _pad_0[0x380];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
};

struct SUPPLY_LIST;

struct WEAPON_SUPPLY_TBL {
    unsigned char _pad_0[0x28];
    SUPPLY_LIST *mpSl;              // +0x28
    unsigned char _pad_2c[0x40 - 0x2c];
};

struct SUPPLY_WEAPON {
    unsigned char _pad_0[0x14];
    unsigned char mStatus;          // +0x14
};

class classWEAPON_SUPPLY {
public:
    unsigned short m0;              // +0x0
    unsigned char m2;               // +0x2
    unsigned char _pad_3[4];
    unsigned char m7;               // +0x7
    unsigned char _pad_8[4];
    WEAPON_SUPPLY_TBL *mpTbl;       // +0xc
    unsigned char _pad_10[4];
    unsigned short mWep_supply_no;  // +0x14
    unsigned char _pad_16[2];
    unsigned short mWep_num;        // +0x18
    unsigned short mWep_num_old;    // +0x1a
    unsigned char _pad_1c[2];
    short m1e;                      // +0x1e
    unsigned char _pad_20[0x30 - 0x20];
    SUPPLY_LIST *mpSl;              // +0x30
    short mLife_per;                // +0x34
    unsigned char _pad_36[0x3a - 0x36];
    short m3a;                      // +0x3a
    SUPPLY_WEAPON *mpWep;           // +0x3c
    unsigned char *mpSet[8];        // +0x40
    unsigned char _pad_60[0x7a - 0x60];
    unsigned short m7a;             // +0x7a

    void weapon_supply_main(void);
    void weapon_supply_main00(void);
    void weapon_supply_main02(void);
    void weapon_supply_main03(void);
    void weapon_supply_main04(void);
    unsigned short search_weapon_count(void);
    int weapon_supply_appeal(void);
    void weapon_supply_normal(void);
    inline int weapon_supply_required(void);
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int, float (*)[4]);
};

extern classWORK_MAN DAT_004e69e0;
extern WORK_LINK *DAT_004e69e8;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;

int Weapon_required_check(void);

static inline int work_count(void)
{
    WORK_LINK *p;
    int cnt = 0;

    for (p = DAT_004e69e8; p; p = p->mpNext) {
        if (!(*p->mpAttr & 8))
            cnt++;
    }
    return cnt;
}

inline int classWEAPON_SUPPLY::weapon_supply_required(void)
{
    WEAPON_SUPPLY_TBL *pWst = &mpTbl[mWep_supply_no];

    if (m2)
        return 0;
    if (!pWst->mpSl)
        return 0;
    if (Weapon_required_check()) {
        if (mpWep)
            return 0;
        m7 = 4;
        m1e = 60;
        mpSl = pWst->mpSl;
        return 1;
    }
    return 0;
}

void classWEAPON_SUPPLY::weapon_supply_main(void)
{
    classPLAYER *pPl;
    int i;

    pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    if (!mpTbl)
        return;
    m0 = work_count();
    if (pPl->mLife_max)
        mLife_per = (pPl->mLife * 100) / pPl->mLife_max;
    if (m7a)
        m7a--;
    if (mpWep && mpWep->mStatus != 0 && mpWep->mStatus != 1) {
        mpWep = 0;
        m3a = -1;
    }
    switch (m7) {
    case 0:
        weapon_supply_main00();
        break;
    case 1:
        if (DAT_004ea170 & 0x80000000)
            break;
        if (DAT_004ea16c & 4)
            break;
        mWep_num_old = mWep_num;
        mWep_num = search_weapon_count();
        pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
        if (!weapon_supply_required()) {
            if (!weapon_supply_appeal())
                weapon_supply_normal();
        }
        break;
    case 2:
        weapon_supply_main02();
        break;
    case 3:
        weapon_supply_main03();
        break;
    case 4:
        weapon_supply_main04();
        break;
    }
    for (i = 0; i < 8; i++) {
        if (mpSet[i] && (*mpSet[i] & 8))
            mpSet[i] = 0;
    }
}

#endif
