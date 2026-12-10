// Recovered from emfa.cpp: emfa_guard_ck at 0x4091a0, 852 bytes.
// group3 clean C

#ifndef RECOVERED_EMFA_GUARD_CK_CPP
#define RECOVERED_EMFA_GUARD_CK_CPP

// emfa_guard_ck at 0x4091a0 (emfa.cpp).
// Decide whether the emfa fighter should guard: tracks how long the target
// has been attacking, watches for thrown weapons and picks a guard action.

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mType;                // +0x4e8
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mFlag;                // +0x20
    float weapon_base_distance_get(int no);
};

struct EMFA_FREE {
    unsigned char _pad_0[4];
    classWEAPON *mpWep;                 // +0x4
    float mDist;                        // +0x8
    short mDir;                         // +0xc
    unsigned char _pad_e[0x16 - 0xe];
    unsigned char m16;                  // +0x16
    unsigned char m17;                  // +0x17
    unsigned char _pad_18[0x1c - 0x18];
    unsigned char mGuard;               // +0x1c
    unsigned char _pad_1d[2];
    unsigned char mAtk_cnt;             // +0x1f
    unsigned char _pad_20[3];
    unsigned char mWait_cnt;            // +0x23
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x30];
    unsigned long mFlag30;              // +0x30
    unsigned char _pad_38[0xb2 - 0x38];
    short mDir;                         // +0xb2
    classWEAPON *em_useful_weapon_sight_search(float r, short dir, short ang, unsigned long a, int b, unsigned long c, int d, int e);
};

class classEMNPC_EX : public classEMNPC_CORE {
public:
    unsigned char _pad_b8[0x514 - 0xb8];
    classCHARACTER *mpTarget;           // +0x514
    unsigned char _pad_518[4];
    classWEAPON *m51c;                  // +0x51c
    classWEAPON *m520;                  // +0x520
    unsigned char _pad_524[0x738 - 0x524];
    unsigned char mEmnpc_rno0;          // +0x738
    unsigned char mEmnpc_rno1;          // +0x739
    unsigned char mEmnpc_rno2;          // +0x73a
    unsigned char mEmnpc_rno3;          // +0x73b
    unsigned char _pad_73c[0x9a0 - 0x73c];
    EMFA_FREE mFree;                    // +0x9a0
};

int Dir_ck(short a, short b, short range);

static inline unsigned char emfa_guard_area_ck(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree;
    classCHARACTER *pChar;
    float dist;
    unsigned char flag;

    pChar = pEm->mpTarget;
    if (pChar) {
        dist = pChar->weapon_base_distance_get(0);
        dist += 20.0f;
    } else {
        dist = 0.0f;
    }
    pFree = &pEm->mFree;
    flag = 0;
    if (pFree->mDist > dist) {
        flag |= 1;
    }
    if (Dir_ck(pEm->mDir, pFree->mDir, 512)) {
        flag |= 2;
    }
    return flag;
}

unsigned char emfa_guard_ck(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree;
    classCHARACTER *pChar;
    classWEAPON *pWep;
    float dist;
    unsigned char result;
    unsigned char act_no;
    unsigned char mode;

    pFree = &pEm->mFree;
    if (!pEm->mpTarget) {
        return 0;
    }
    if (pFree->mWait_cnt < 255) {
        if (!(pEm->mpTarget->mFlag & (12UL << 32))) {
            pFree->mWait_cnt++;
        }
    }
    if (pEm->mpTarget->mFlag & 0x80000000UL) {
        pFree->mGuard = 10;
        pFree->mWait_cnt = 0;
    }
    if (pEm->mpTarget->mFlag & (4UL << 32)) {
        if (pFree->mAtk_cnt < 255) {
            pFree->mAtk_cnt++;
        }
    } else if (!(pEm->mpTarget->mFlag & 0x40000000)) {
        pFree->mAtk_cnt = 0;
    }
    if (pEm->mpTarget->mFlag & (8UL << 32)) {
        pWep = pEm->em_useful_weapon_sight_search(600.0f, 768, -1, 0, 3, 0, -1, 0);
        if (pWep) {
            pFree->mpWep = pWep;
            pFree->mGuard = 10;
        } else {
            pFree->mpWep = 0;
        }
    } else if (pFree->mpWep) {
        pFree->mpWep = 0;
    }
    if (pFree->mGuard) {
        if (!((pFree->m17 & 1) && (pEm->mpTarget->mFlag & 0x40000000))) {
            if (!(pEm->mFlag30 & 8)) {
                pFree->mGuard--;
            }
        }
        result = 0;
        if (pFree->m17 & 1) {
            if (!emfa_guard_area_ck(pEm)) {
                result = 1;
            }
            if (pFree->mpWep) {
                result = 2;
            }
        }
        if (result) {
            switch (result) {
            case 1:
                if (pEm->m51c || pEm->m520) {
                    act_no = 42;
                    mode = 0;
                } else {
                    act_no = 1;
                    mode = 1;
                }
                break;
            case 2:
                pWep = pEm->m51c;
                if ((pWep && (pWep->mType & 3) == 3) || pEm->m520) {
                    act_no = 42;
                    mode = 0;
                } else {
                    act_no = 4;
                    mode = 2;
                }
                break;
            }
            pFree->mGuard = 0;
            pFree->m17 &= ~1;
            pEm->mFree.m16 = 0;
            pEm->mEmnpc_rno0 = act_no;
            pEm->mEmnpc_rno1 = mode;
            pEm->mEmnpc_rno2 = 0;
            pEm->mEmnpc_rno3 = 0;
            return 1;
        }
    }
    return 0;
}

#endif
