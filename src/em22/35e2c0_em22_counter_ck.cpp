// Recovered from em22.cpp: em22_counter_ck at 0x35e2c0, 608 bytes.
// group3 clean C

#ifndef RECOVERED_EM22_COUNTER_CK_CPP
#define RECOVERED_EM22_COUNTER_CK_CPP

// Recovered from em22.cpp: em22_counter_ck at 0x35e2c0, 608 bytes.

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;                     // +0x02
    unsigned char _pad_3[0x4e8 - 3];
    unsigned long mAttr;                   // +0x4e8
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x20
    unsigned char _pad_28[0x51c - 0x28];
    classWEAPON * mpWeapon[2];             // +0x51c
};

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;                           // +0x0c
    short mDir;                            // +0x10
    unsigned char _pad_12[0x2c - 0x12];
    signed char m2c;                       // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;                     // +0x35
    unsigned char m36;                     // +0x36
    unsigned char m37;                     // +0x37
    unsigned char m38;                       // +0x38
    unsigned char m39;                       // +0x39
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;                   // +0x016
    unsigned char mRno3;                   // +0x017
    unsigned char _pad_18[0xb2 - 0x18];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0x4c9 - 0xb4];
    signed char mGuard_flag;               // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classCHARACTER * mpTarget;             // +0x514
    unsigned char _pad_518[4];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x739 - 0x524];
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char mPl_wep_type;            // +0x73a
    unsigned char _pad_73b[0x9a0 - 0x73b];
    EM22_FREE mFree;                       // +0x9a0
};

extern "C" short Dir_ck(short, short, short);

static inline void em22_battle_mode_set(classEMNPC_EX * pEm, int no, int flag = 0)
{
    EM22_FREE * pFree = &pEm->mFree;

    pEm->mRno2 = no;
    pEm->mRno3 = 0;
    pEm->mEmnpc_rno1 = 0;
    pEm->mGuard_flag = 0;
    pFree->m2c = 0;
    pFree->m35 = flag;
    if (pEm->mMuteki_flag < 0) {
        pEm->mMuteki_flag = 1;
    }
    if (pFree->m38) {
        pFree->m38--;
    }
    if (pFree->m39) {
        pFree->m39--;
    }
}

unsigned char em22_counter_ck(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree;
    classCHARACTER * pChar;
    classWEAPON * pWep;
    unsigned char result;

    pChar = pEm->mpTarget;
    pFree = &pEm->mFree;
    if (pChar && (pChar->mCondition & 0x80000000) && pFree->mDist < 400.0f
        && !Dir_ck(pEm->mDir_y, pFree->mDir, 0x300)) {
        pWep = pChar->mpWeapon[0];
        result = 0;
        if (pFree->m2c) {
            switch (pEm->mPl_wep_type) {
            case 0:
                if (!pWep) {
                    result = 1;
                }
                break;
            case 1:
            case 2:
                if (pWep) {
                    switch (pWep->mAttr & 3) {
                    case 1:
                        result = 1;
                        break;
                    }
                } else {
                    result = 1;
                }
                break;
            }
        }
        if (result) {
            if (pEm->mpWeapon[0]) {
                if (pEm->mpWeapon[0]->mId != 188) {
                    em22_battle_mode_set(pEm, 32);
                } else {
                    em22_battle_mode_set(pEm, 30);
                }
            } else {
                em22_battle_mode_set(pEm, 30);
            }
            return 1;
        }
    }
    return 0;
}

#endif
