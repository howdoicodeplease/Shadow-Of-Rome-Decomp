// Recovered from em22.cpp: em22_guard_ck at 0x35e640, 588 bytes.
// tooling clean C

#ifndef RECOVERED_EM22_GUARD_CK_CPP
#define RECOVERED_EM22_GUARD_CK_CPP

// em22_guard_ck at 0x35e640 (em22.cpp): whether em22 starts guarding (1).
// Against a target holding a ranged weapon (condition bit 35) it watches
// for a usable weapon in sight; otherwise it guards when the target is in
// front within weapon reach + 50.

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    float weapon_base_distance_get(int parts);
};

struct EM22_FREE {
    unsigned char _pad_0[4];
    classWEAPON *mpWep;             // +0x4
    unsigned char _pad_8[4];
    float mDist;                    // +0xc
    short mDir;                     // +0x10
    unsigned char _pad_12[4];
    signed char m16;                // +0x16
    unsigned char _pad_17[2];
    unsigned char m19;              // +0x19
    unsigned char _pad_1a[0x2c - 0x1a];
    unsigned char m2c;              // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;              // +0x35
    unsigned char _pad_36[2];
    unsigned char m38;              // +0x38
    unsigned char m39;              // +0x39
};

class classEMNPC_CORE {
public:
    classWEAPON *em_useful_weapon_sight_search(float, short, short, unsigned long, int, unsigned long, int, int);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0xb2 - 0x18];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x4c9 - 0xb4];
    unsigned char m4c9;             // +0x4c9
    unsigned char _pad_4ca[3];
    signed char m4cd;               // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classCHARACTER *mpTarget;       // +0x514
    unsigned char _pad_518[0x739 - 0x518];
    unsigned char m739;             // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM22_FREE mFree;                // +0x9a0
};

int em22_guard_ck_sub(classEMNPC_EX *pEm);
int Dir_ck(short dir0, short dir1, short range);

static inline void em22_guard_set(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree = &pEm->mFree;

    pEm->mRno2 = 34;
    pEm->mRno3 = 0;
    pEm->m739 = 0;
    pEm->m4c9 = 0;
    pEm->mFree.m2c = 0;
    pEm->mFree.m35 = 0;
    if (pEm->m4cd < 0) {
        pEm->m4cd = 1;
    }
    if (pFree->m38) {
        pFree->m38--;
    }
    if (pFree->m39) {
        pFree->m39--;
    }
}

unsigned char em22_guard_ck(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree = &pEm->mFree;
    classCHARACTER *pChar;
    classWEAPON *pWep;
    float dist;
    float dist2;

    if (em22_guard_ck_sub(pEm)) {
        return 0;
    }
    if (pEm->mpTarget->mCondition & 0x800000000UL) {
        pWep = ((classEMNPC_CORE *)pEm)->em_useful_weapon_sight_search(600.0f, 768, -1, 0, 3, 0, -1, 0);
        if (pWep) {
            if (pWep->mId != 32) {
                pFree->mpWep = pWep;
                if (pFree->m19) {
                    em22_guard_set(pEm);
                    pFree->m16 = 0;
                    return 1;
                }
            } else {
                pFree->mpWep = 0;
            }
        } else {
            pFree->mpWep = 0;
        }
    } else {
        if (pFree->mpWep) {
            pFree->mpWep = 0;
        }
        if (pFree->m16 && pFree->m19 && !(unsigned char)Dir_ck(pEm->mDir_y, pFree->mDir, 512)) {
            pChar = pEm->mpTarget;
            dist = pChar->weapon_base_distance_get(0);
            dist2 = pChar->weapon_base_distance_get(1);
            if (dist < dist2) {
                dist = dist2;
            }
            dist += 50.0f;
            if (pFree->mDist < dist) {
                em22_guard_set(pEm);
                pFree->m16 = 0;
                return 1;
            }
        }
    }
    return 0;
}

#endif
