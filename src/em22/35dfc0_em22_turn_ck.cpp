// Recovered from em22.cpp: em22_turn_ck at 0x35dfc0, 484 bytes.
// group2: em22_turn_ck (turn_set inline thrice)

// em22_turn_ck at 0x35dfc0, 484 bytes.

#ifndef RECOVERED_EM22_TURN_CK_CPP
#define RECOVERED_EM22_TURN_CK_CPP

class classCHARACTER;

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;                        // +0x0c
    short mDir;                         // +0x10
    unsigned char _pad_12[0x2c - 0x12];
    unsigned char m2c;                  // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;                  // +0x35
    unsigned char _pad_36[2];
    unsigned char m38;                  // +0x38
    unsigned char m39;                  // +0x39
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2;                // +0x16
    unsigned char mRno3;                // +0x17
    unsigned char _pad_18[0xb2 - 0x18];
    short mDir_y;                       // +0xb2
    unsigned char _pad_b4[0x4c9 - 0xb4];
    signed char mGuard_flag;            // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;           // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classCHARACTER *mpTarget;           // +0x514
    unsigned char _pad_518[0x739 - 0x518];
    unsigned char mEmnpc_rno1;          // +0x739
    unsigned char mEmnpc_rno2;          // +0x73a
    unsigned char _pad_73b[0x9a0 - 0x73b];
    EM22_FREE mFree;                    // +0x9a0
};

short Dir_ck(short, short, short);

static inline void em22_turn_set(classEMNPC_EX *pEm)
{
    EM22_FREE *pF = &pEm->mFree;

    pEm->mRno2 = 3;
    pEm->mRno3 = 0;
    pEm->mEmnpc_rno1 = 0;
    pEm->mGuard_flag = 0;
    pF->m2c = 0;
    pF->m35 = 0;
    if (pEm->mMuteki_flag < 0)
        pEm->mMuteki_flag = 1;
    if (pF->m38)
        pF->m38--;
    if (pF->m39)
        pF->m39--;
}

unsigned char em22_turn_ck(classEMNPC_EX *pEm)
{
    short result;
    EM22_FREE *pFree;

    pFree = &pEm->mFree;
    if (!pEm->mEmnpc_rno1)
        return 0;
    if (pEm->mpTarget) {
        result = Dir_ck(pEm->mDir_y, pFree->mDir, 200);
        if (result) {
            switch (pEm->mEmnpc_rno2) {
            case 0:
                if (pFree->mDist < 300.0f)
                    em22_turn_set(pEm);
                else
                    em22_turn_set(pEm);
                break;
            case 1:
            case 2:
                em22_turn_set(pEm);
                break;
            }
            return 1;
        }
    } else {
        return 0;
    }
    return 0;
}

#endif
