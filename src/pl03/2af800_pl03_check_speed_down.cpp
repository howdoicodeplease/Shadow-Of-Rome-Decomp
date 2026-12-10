// Recovered from pl03.cpp: pl03_check_speed_down at 0x2af800, 408 bytes.
// pl03_check_speed_down: inlines share the mFlag mask

#ifndef RECOVERED_PL03_CHECK_SPEED_DOWN_CPP
#define RECOVERED_PL03_CHECK_SPEED_DOWN_CPP

class classCTRL_FREE {
public:
    char pad0[0x40];
    int m40;
};

class classCTRL {
public:
    char pad0[0x248];
    float m248;
    char pad24c[0x3a4 - 0x24c];
    classCTRL_FREE *mpFree;
};

class classPLAYER {
public:
    char pad0[0x14];
    union {
        unsigned int mRno;
        unsigned char mRno0;
    };
    char pad18[0x20 - 0x18];
    unsigned long mFlag;
    char pad28[0x38c - 0x28];
    classCTRL *mpCtrl;
    char pad390[0x514 - 0x390];
    void *mp514;
    char pad518[0x7ec - 0x518];
    unsigned int m7ec;
    char pad7f0[0x7f4 - 0x7f0];
    unsigned int m7f4;
};

unsigned int pl03_equip_exchange_ck(classPLAYER *pPl);

static inline int pl03_speed_up_ck(classPLAYER *pPl)
{
    if (pPl->mpCtrl->mpFree->m40 >= 4096 && !(pPl->mpCtrl->m248 <= 7.0f)) {
        if (pPl->m7f4 & 0x10000)
            return 1;
        if (pPl->m7f4 & 0x1000000)
            return 2;
    }
    return 0;
}

static inline int pl03_ck_a(classPLAYER *pPl)
{
    if (pPl->mFlag & 0x20000000000000UL)
        return 0;
    if (pPl->m7ec & 0x40000)
        return 1;
    return 0;
}

static inline int pl03_ck_b(classPLAYER *pPl)
{
    if (pPl->mFlag & 0x20000000000000UL)
        return 0;
    if (pPl->mp514)
        return 1;
    return 0;
}

unsigned int pl03_check_speed_down(classPLAYER *pPl)
{
    int flag;

    if ((flag = pl03_equip_exchange_ck(pPl)) != 0) {
        pPl->mRno = ((flag - 1) << 24) + 0x2900 + pPl->mRno0;
        return 1;
    }
    if (!pl03_ck_a(pPl)) {
        if (pl03_ck_b(pPl))
            pPl->mRno = pPl->mRno0 + 0x1900;
        else
            pPl->mRno = pPl->mRno0;
        return 1;
    }
    if ((flag = pl03_speed_up_ck(pPl)) != 0) {
        pPl->mRno = ((flag - 1) << 24) + 0x1d00 + pPl->mRno0;
        return 1;
    }
    return 0;
}

#endif
