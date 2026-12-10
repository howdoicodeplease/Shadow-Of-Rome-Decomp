// Recovered from c_pause_menu.cpp: init at 0x34a900, 336 bytes.
// Fable clean C

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// classPAUSE_MENU::init at 0x34a900, 336 bytes.
// Resets the pause menu. The normal item table is used unless the current
// area and the player's item level are in the restart area table, which
// selects the restart table and the start cursor. In the colosseum mode the
// matching colosseum table is used instead. Then the items are counted.

#ifndef RECOVERED_PAUSE_MENU_INIT_CPP
#define RECOVERED_PAUSE_MENU_INIT_CPP

struct _PAUSE_MENU_TBL {
    signed char mId;
    char pad1[3];
};

struct _RESTART_AREA_TBL {
    short mArea;
    signed char mCursor;
    signed char mLv;
};

class classPAUSE_MENU {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char mCursor;
    unsigned char m4;
    unsigned char m5;
    unsigned char mNum;
    unsigned char m7;
    char pad8[2];
    short m0a;
    char padc[4];
    _PAUSE_MENU_TBL *mpTbl;
    void init(int mode);
};

extern _RESTART_AREA_TBL DAT_0046faa0[];
extern _PAUSE_MENU_TBL DAT_0046fbb0[];
extern _PAUSE_MENU_TBL DAT_0046fbd0[];
extern _PAUSE_MENU_TBL DAT_0046fc00[];
extern _PAUSE_MENU_TBL DAT_0046fc20[];
extern unsigned short DAT_004be2e8;
extern unsigned short DAT_004be338;
extern unsigned char DAT_004be318;

static inline bool pl_kind_is_main(unsigned short id)
{
    return ((id >> 4) & 0xf) == 0 || ((id >> 4) & 0xf) == 3;
}

static inline unsigned char pl_item_lv(unsigned short id)
{
    unsigned char lv;

    if (pl_kind_is_main(id)) {
        return 0;
    }
    if (((id >> 4) & 0xf) == 1) {
        lv = 1;
    } else {
        lv = 2;
    }
    return lv;
}

void classPAUSE_MENU::init(int mode)
{
    _PAUSE_MENU_TBL *pTbl;
    _RESTART_AREA_TBL *pRat;

    m0 = 0;
    m1 = 0;
    m2 = 0;
    mCursor = 0;
    m4 = 0;
    m5 = 0;
    m0a = 0;
    mNum = 0;
    m7 = 4;
    mpTbl = DAT_0046fbb0;
    for (pRat = DAT_0046faa0; pRat->mArea >= 0; pRat++) {
        if (pRat->mArea == DAT_004be2e8 && pRat->mLv == pl_item_lv(DAT_004be338)) {
            mpTbl = DAT_0046fbd0;
            mCursor = pRat->mCursor;
            break;
        }
    }
    if (DAT_004be318) {
        if (mpTbl == DAT_0046fbb0) {
            mpTbl = DAT_0046fc00;
        } else {
            mpTbl = DAT_0046fc20;
        }
    }
    for (pTbl = mpTbl; pTbl->mId >= 0; pTbl++) {
        mNum++;
    }
}

#endif

#endif
