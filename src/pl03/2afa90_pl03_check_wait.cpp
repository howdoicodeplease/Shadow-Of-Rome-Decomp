// Recovered from pl03.cpp: pl03_check_wait at 0x2afa90, 512 bytes.

#ifndef RECOVERED_PL03_CHECK_WAIT_CPP
#define RECOVERED_PL03_CHECK_WAIT_CPP

class classOBJ_MODEL;

struct PL_CHK_WORK {
    unsigned char _pad_0[0x40];
    int m40;                        // +0x40
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x248];
    float m248;                     // +0x248
    unsigned char _pad_24c[0x3a4 - 0x24c];
    PL_CHK_WORK *m3a4;              // +0x3a4
};

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x38c - 0x28];
    classCHARACTER *m38c;           // +0x38c
    unsigned char _pad_390[0x514 - 0x390];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[0x7ec - 0x518];
    unsigned int m7ec;              // +0x7ec
    unsigned char _pad_7f0[4];
    unsigned int m7f4;              // +0x7f4
};

unsigned int pl03_equip_exchange_ck(classPLAYER *pPl);

#define RNO_SET(p, v) (*(unsigned int *)&(p)->mRno0 = (v) + (p)->mRno0)

static inline int pl03_ck_target(classPLAYER *pPl)
{
    if (pPl->mCondition & 0x20000000000000UL) return 0;
    if (pPl->mpTarget) return 1;
    return 0;
}

static inline int pl03_ck_7f4(classPLAYER *pPl)
{
    if (pPl->mCondition & 0x20000000000000UL) return 0;
    if (pPl->m7f4 & 0x20000) return 1;
    return 0;
}

static inline int pl03_ck_7ec(classPLAYER *pPl)
{
    if (pPl->mCondition & 0x20000000000000UL) return 0;
    if (pPl->m7ec & 0x40000) return 1;
    return 0;
}

static inline int pl03_ck_appeal(classPLAYER *pPl)
{
    if (pPl->m38c->m3a4->m40 >= 4096 && pPl->m38c->m248 > 7.0f) {
        if (pPl->m7f4 & 0x10000) return 1;
        if (pPl->m7f4 & 0x1000000) return 2;
    }
    return 0;
}

unsigned int pl03_check_wait(classPLAYER *pPl)
{
    int no;

    if ((no = pl03_equip_exchange_ck(pPl))) {
        RNO_SET(pPl, ((no - 1) << 24) + 0x2900);
        return 1;
    }
    if (pl03_ck_target(pPl)) {
        RNO_SET(pPl, 0x1900);
        return 1;
    }
    if (pl03_ck_7f4(pPl)) {
        RNO_SET(pPl, 0x100);
        return 1;
    }
    if (pl03_ck_7ec(pPl)) {
        RNO_SET(pPl, 0x200);
        return 1;
    }
    if ((no = pl03_ck_appeal(pPl))) {
        RNO_SET(pPl, ((no - 1) << 24) + 0x1d00);
        return 1;
    }
    return 0;
}

#endif
