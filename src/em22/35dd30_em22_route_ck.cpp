// Recovered from em22.cpp: em22_route_ck at 0x35dd30, 240 bytes.
// em22_route_ck

#ifndef RECOVERED_EM22_ROUTE_CK_CPP
#define RECOVERED_EM22_ROUTE_CK_CPP

// em22_route_ck at 0x35dd30 (240 bytes, em22.cpp).

class classADJ_SCR_MAN;

struct EM22_WORK {
    unsigned char _pad_0[0x38];
    unsigned char m38;         // +0x38
    unsigned char m39;         // +0x39
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[17];
    unsigned char mSub_type;   // +0x11
    unsigned char _pad_12[4];
    unsigned char mRno2;       // +0x16
    unsigned char mRno3;       // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    float mPos[4];             // +0x90
    unsigned char _pad_a0[0x4c9 - 0xa0];
    signed char mGuard_flag;   // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;  // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classEMNPC_EX * mpTarget;  // +0x514
    unsigned char _pad_518[0x739 - 0x518];
    unsigned char mEmnpc_rno1; // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM22_WORK mWork;           // +0x9a0
};

extern unsigned char DAT_004c8a60[];

extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);

unsigned char em22_route_ck(classEMNPC_EX * pEm)
{
    EM22_WORK * pWk;

    if (pEm->mSub_type)
        return 0;
    if (!pEm->mEmnpc_rno1)
        return 0;
    if (pEm->mpTarget && (Adj_scr_line_check((classADJ_SCR_MAN *)DAT_004c8a60, 1, pEm->mpTarget->mPos, pEm->mPos, 0, 0) & 1)) {
        pEm->mRno2 = 13;
        pEm->mRno3 = 0;
        pEm->mEmnpc_rno1 = 0;
        pEm->mGuard_flag = 0;
        *((unsigned char *)pEm + 0x9cc) = 0;
        *((unsigned char *)pEm + 0x9d5) = 0;
        pWk = &pEm->mWork;
        if (pEm->mMuteki_flag < 0)
            pEm->mMuteki_flag = 1;
        if (pWk->m38)
            pWk->m38--;
        if (pWk->m39)
            pWk->m39--;
        return 1;
    }
    return 0;
}

#endif
