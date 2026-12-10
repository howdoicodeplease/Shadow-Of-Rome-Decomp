// Recovered from em2e.cpp: em2e_pole_up_ck at 0x3789c0, 224 bytes.
// big10 clean C

// Recovered from em2e.cpp: em2e_pole_up_ck at 0x3789c0, 224 bytes.
// Checks whether enemy 2e should climb its pole: when it holds a pole (and is
// not idling in state 53) it clears its jump flag, picks a random climb timer
// (30..149) and a random count (2..4), and switches to state 0x103.

#ifndef RECOVERED_EM2E_POLE_UP_CK_CPP
#define RECOVERED_EM2E_POLE_UP_CK_CPP

struct EM2E_FREE {
    unsigned char _pad_0[0x3c];
    short m3c;                      // +0x3c
    short m3e;                      // +0x3e
    unsigned char _pad_40[6];
    unsigned char m46;              // +0x46
    unsigned char m47;              // +0x47
    unsigned char _pad_48[4];
    unsigned char mHold;            // +0x4c
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[0x4c8 - 0x17];
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0x738 - 0x4c9];
    unsigned char mEmnpc_rno0;      // +0x738
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM2E_FREE mFree;                // +0x9a0
};

extern unsigned int DAT_004ec270;

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

unsigned char em2e_pole_up_ck(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree = &pEm->mFree;

    if (pEm->mEmnpc_rno1 == 0 && pEm->mRno2 == 53) {
        return 0;
    }
    if (pFree->mHold) {
        pEm->mJump_flag = 0;
        pFree->m3e = RAND() % 120 + 30;
        pFree->m3c = 100;
        pFree->m46 = RAND() % 3 + 2;
        pFree->m47 = 0;
        *(int *)&pEm->mEmnpc_rno0 = 259;
        return 1;
    }
    return 0;
}

#endif
