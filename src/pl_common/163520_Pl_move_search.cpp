// Recovered from pl_common.cpp: Pl_move_search at 0x163520, 612 bytes.
// big10 clean C

#ifndef RECOVERED_PL_MOVE_SEARCH_CPP
#define RECOVERED_PL_MOVE_SEARCH_CPP

// Pl_move_search  0x163520  (612 bytes)
// from pl_common.cpp.  Player "search" move: plays the search motion once,
// then each frame raises the condition bits for the lock-on and weapon
// checks this state allows.

class MOTION {
public:
    virtual void f0(void);
    virtual int f1(int);                     // vtable +0x0c
    virtual void set(unsigned int, unsigned int);    // vtable +0x10
};

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;            // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x1f4];
    MOTION *mpMotion;               // +0x21c
    unsigned char _pad_220[0x228];
    unsigned long mWep_able;        // +0x448
    unsigned char _pad_450[0x7a];
    signed char m4ca;               // +0x4ca
    unsigned char _pad_4cb[0x55];
    classWEAPON *mpWep;             // +0x520
    unsigned char _pad_524[0x1ac];
    short m6d0;                     // +0x6d0
    unsigned char _pad_6d2[0x11a];
    unsigned int m7ec;              // +0x7ec
};

extern unsigned int DAT_004ea16c;
extern unsigned int DAT_005233a4;
extern unsigned int DAT_00552230;

int Pl_wait_param_set(classPLAYER *pPl, int flag);

static inline int lockon_check(classPLAYER *pPl)
{
    if (pPl->mWep_able & 0xc0) {
        if (!(DAT_00552230 & 0x40000))
            return 0;
    } else {
        if (!(DAT_00552230 & 0x10000))
            return 0;
    }
    if (pPl->m6d0)
        return pPl->m6d0;
    if (pPl->m7ec & 0x800000)
        return 1;
    return 0;
}

static inline int wep_check(classPLAYER *pPl)
{
    classWEAPON *pWep = pPl->mpWep;

    if (pPl->m7ec & 0x10000) {
        if (!(pPl->mWep_able & 0xc0))
            return 1;
        if (!(pPl->m7ec & 0x400000) || (pWep && (pWep->mAttr & 0x800000000000UL)))
            return 1;
        return 2;
    }
    return 0;
}

unsigned int Pl_move_search(classPLAYER *pPl)
{
    unsigned int motion0;

    DAT_005233a4 = 0;
    switch (pPl->mRno2) {
    case 0:
        if (pPl->mRno3 == 0) {
            if (pPl->m4ca)
                motion0 = 195;
            else
                motion0 = 0;
        } else {
            if (pPl->m4ca)
                motion0 = 189;
            else
                motion0 = 31;
        }
        pPl->mpMotion->set(motion0 | 0xa00, 80);
        pPl->mRno2++;
    case 1:
        DAT_004ea16c |= 0x40000;
        pPl->mRno2 += 2;
        break;
    case 2:
        DAT_004ea16c |= 0x40000;
        pPl->mRno2++;
        break;
    case 3:
        Pl_wait_param_set(pPl, 0);
        break;
    }
    pPl->mCondition |= 1;
    if (lockon_check(pPl))
        pPl->mCondition |= 0x80;
    if (wep_check(pPl))
        pPl->mCondition |= 0x4000000;
    return 0;
}

#endif
