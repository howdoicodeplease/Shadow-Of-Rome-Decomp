// Recovered from pl_common.cpp: pl_move_search_body_sub00 at 0x160fd0, 424 bytes.
// pl_move_search_body_sub00: switch + inline weapon handover

#ifndef RECOVERED_PL_MOVE_SEARCH_BODY_SUB00_CPP
#define RECOVERED_PL_MOVE_SEARCH_BODY_SUB00_CPP

class classPLAYER;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void v2(int, int);
};

class classWEAPON {
public:
    char pad0[900];
    classPLAYER *pOwner;
    char pad388[0x395 - 0x388];
    unsigned char mHand;
    unsigned char m396;
    void status_set(int);
};

class classWORK514 {
public:
    char pad0[0x448];
    unsigned long long m448;
};

class classPLAYER {
public:
    char pad0[0x16];
    unsigned char mRno2;
    char pad17[0x21c - 0x17];
    classMOTION_SPLINE *mpMotion;
    char pad220[0x270 - 0x220];
    short mSearch_type;
    char pad272[0x514 - 0x272];
    classWORK514 *mp514;
    char pad518[0x550 - 0x518];
    classWEAPON *mpWep[2];
};

void after_search_get_item();
void set_search_common_status(signed char);
void after_search_get_head();
void after_search_get_cloth();

static inline void wep_get(classPLAYER *pPl)
{
    if (pPl->mpWep[0]) {
        pPl->mpWep[0]->pOwner = pPl;
        pPl->mpWep[0]->mHand = 0;
        pPl->mpWep[0]->m396 = 127;
        pPl->mpWep[0]->status_set(2);
    }
    if (pPl->mpWep[1]) {
        pPl->mpWep[1]->pOwner = pPl;
        pPl->mpWep[1]->mHand = 1;
        pPl->mpWep[1]->m396 = 127;
        pPl->mpWep[1]->status_set(2);
    }
}

unsigned int pl_move_search_body_sub00(classPLAYER *pPl)
{
    switch (pPl->mSearch_type) {
    case 0:
        after_search_get_item();
        set_search_common_status(-1);
        break;
    case 3:
        wep_get(pPl);
        after_search_get_head();
        set_search_common_status(-1);
        return 1;
    case 4:
        if ((pPl->mp514->m448 & 7) != 3) {
            wep_get(pPl);
            after_search_get_cloth();
        } else {
            pPl->mpMotion->v2(0xab3, 0x40);
            pPl->mRno2 = 6;
        }
        set_search_common_status(-1);
        return 1;
    }
    return 0;
}

#endif
