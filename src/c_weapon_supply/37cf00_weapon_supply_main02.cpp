// Recovered from c_weapon_supply.cpp: weapon_supply_main02 at 0x37cf00, 704 bytes.
// clean C; rand and the audience-object walk in static inlines (DWARF lists only pWst/pSl)

// classWEAPON_SUPPLY::weapon_supply_main02 at 0x37cf00 (c_weapon_supply.cpp)
// Picks the next supply entry of the current table (at random or in turn,
// skipping restricted weapons while m60 is set), hands it to the gallery,
// the matching audience object or the wood box, and then counts down the
// supply count and sets the next wait (or ends the supply).

#ifndef RECOVERED_WEAPON_SUPPLY_MAIN02_CPP
#define RECOVERED_WEAPON_SUPPLY_MAIN02_CPP

struct SUPPLY_POINT;

struct SUPPLY_LIST {
    unsigned char mKind;            // +0x0
    unsigned char mWep;             // +0x1
    unsigned char mId;              // +0x2
    unsigned char m3;               // +0x3
    unsigned char mType;            // +0x4
    signed char mNo;                // +0x5
};

struct WEAPON_SUPPLY_TBL {
    unsigned char _pad_0[0x12];
    unsigned char mSel_type;        // +0x12
    unsigned char mSl_num;          // +0x13
    SUPPLY_POINT *mpSp;             // +0x14
    SUPPLY_LIST *mpSl;              // +0x18
    unsigned short mEnd_wait;       // +0x1c
    unsigned short mWait;           // +0x1e
    unsigned char _pad_20[0x40 - 0x20];
};

class classAUD_OBJ {
public:
    unsigned char _pad_0[0x18];
    unsigned char mNo;              // +0x18
    unsigned char mWep;             // +0x19
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *mpNext;
    classAUD_OBJ *mpWork;
};

class classWORK_MAN {
public:
    WORK_MAN_LIST *list_search(unsigned char group, unsigned char id, unsigned char type, WORK_MAN_LIST *pList);
};

class classWEAPON_SUPPLY {
public:
    unsigned char _pad_0[7];
    unsigned char m7;               // +0x7
    unsigned char _pad_8[4];
    WEAPON_SUPPLY_TBL *mpTbl;       // +0xc
    int mCnt;                       // +0x10
    unsigned short mWep_supply_no;  // +0x14
    unsigned short mSl_no;          // +0x16
    unsigned char _pad_18[4];
    unsigned short m1c;             // +0x1c
    unsigned short m1e;             // +0x1e
    unsigned char _pad_20[0x60 - 0x20];
    short m60;                      // +0x60
    void weapon_supply_main02(void);
    void weapon_supply_gallery(SUPPLY_LIST *pSl, SUPPLY_POINT *pSp);
    void weapon_supply_wood_box(SUPPLY_LIST *pSl, SUPPLY_POINT *pSp);
};

extern classWORK_MAN DAT_004e69e0;
extern unsigned int DAT_004ec270;

static inline int sl_skip(classWEAPON_SUPPLY *pWs, SUPPLY_LIST *pSl)
{
    if (pSl->mKind != 4)
        return 0;
    switch (pSl->mWep) {
    case 48:
    case 49:
    case 146:
    case 149:
    case 161:
        if (pWs->m60)
            return 1;
        break;
    }
    return 0;
}

static inline unsigned int rand_get(void)
{
    unsigned int r;

    r = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5;
    DAT_004ec270 = r;
    return r;
}

static inline void aud_wep_set(SUPPLY_LIST *pSl)
{
    WORK_MAN_LIST *pList;
    classAUD_OBJ *pObj;

    pList = DAT_004e69e0.list_search(8, 61, 0, 0);
    while (pList) {
        pObj = pList->mpWork;
        if (pObj->mNo == pSl->mNo) {
            if (!pObj->mWep)
                pObj->mWep = pSl->mWep ? pSl->mWep : 255;
            break;
        }
        if (!pList->mpNext)
            break;
        pList = DAT_004e69e0.list_search(8, 61, 0, pList->mpNext);
    }
}

void classWEAPON_SUPPLY::weapon_supply_main02(void)
{
    WEAPON_SUPPLY_TBL *pWst;
    SUPPLY_LIST *pSl;

    pWst = &mpTbl[mWep_supply_no];
    if (m1e) {
        m1e--;
        return;
    }
    do {
        pSl = pWst->mpSl;
        switch (mpTbl->mSel_type) {
        case 0:
            mSl_no = rand_get() % pWst->mSl_num;
            pSl += mSl_no;
            break;
        case 1:
            pSl += mSl_no;
            mSl_no++;
            if (mSl_no >= pWst->mSl_num)
                mSl_no = 0;
            break;
        }
    } while (sl_skip(this, pSl));
    switch (pSl->mType) {
    case 0:
        weapon_supply_gallery(pSl, pWst->mpSp);
        break;
    case 1:
        aud_wep_set(pSl);
        break;
    case 2:
        weapon_supply_wood_box(pSl, pWst->mpSp);
        break;
    }
    if (mCnt)
        mCnt--;
    if (mCnt) {
        m1e = pWst->mWait;
    } else {
        m7 = 1;
        m1c = pWst->mEnd_wait;
    }
}

#endif
