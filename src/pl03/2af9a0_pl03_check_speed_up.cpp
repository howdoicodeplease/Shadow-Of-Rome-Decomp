// Recovered from pl03.cpp: pl03_check_speed_up at 0x2af9a0, 240 bytes.
// pl03_check_speed_up

#ifndef RECOVERED_PL03_CHECK_SPEED_UP_CPP
#define RECOVERED_PL03_CHECK_SPEED_UP_CPP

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
    char pad18[0x38c - 0x18];
    classCTRL *mpCtrl;
    char pad390[0x7f4 - 0x390];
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

unsigned int pl03_check_speed_up(classPLAYER *pPl)
{
    int flag;

    if ((flag = pl03_equip_exchange_ck(pPl)) != 0) {
        pPl->mRno = ((flag - 1) << 24) + 0x2900 + pPl->mRno0;
        return 1;
    }
    if ((flag = pl03_speed_up_ck(pPl)) != 0) {
        pPl->mRno = ((flag - 1) << 24) + 0x1d00 + pPl->mRno0;
        return 1;
    }
    return 0;
}

#endif
