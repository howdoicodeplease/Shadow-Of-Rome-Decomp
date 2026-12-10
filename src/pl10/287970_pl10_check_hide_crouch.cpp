// Recovered from pl10.cpp: pl10_check_hide_crouch at 0x287970, 284 bytes.
// pl10 hide check matched (group2)

#ifndef RECOVERED_PL10_CHECK_HIDE_CROUCH_CPP
#define RECOVERED_PL10_CHECK_HIDE_CROUCH_CPP

// pl10_check_hide_crouch (pl10.cpp).

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;           // +0x14
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
};

extern "C" unsigned int Pl_hide_ck(classPLAYER *, unsigned int);
extern "C" unsigned int Pl_crouch_ck(classPLAYER *);
extern "C" unsigned int Pl_hide_search_ck(classPLAYER *, unsigned int);
extern "C" unsigned int Pl_hide_walk_ck(classPLAYER *, unsigned int);

unsigned int pl10_check_hide_crouch(classPLAYER * pPl)
{
    int flag0;
    int flag1;

    if ((flag0 = Pl_hide_ck(pPl, 1)) >= 0) {
        if (!Pl_crouch_ck(pPl)) {
            *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x1001600;
            return 1;
        }
        flag1 = Pl_hide_search_ck(pPl, 1);
        if (flag1 > 0) {
            *(unsigned int *)&pPl->mRno0 = ((flag1 - 1) << 24) + 0x1500 + pPl->mRno0;
            return 1;
        }
        flag1 = Pl_hide_walk_ck(pPl, 0);
        if (flag1 > 0) {
            *(unsigned int *)&pPl->mRno0 = ((flag1 - 1) << 24) + 0x1200 + pPl->mRno0;
            return 1;
        }
        if (!flag0) {
            *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x41400;
            return 1;
        }
    } else {
        *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x3c00;
        return 1;
    }
    return 0;
}

#endif
