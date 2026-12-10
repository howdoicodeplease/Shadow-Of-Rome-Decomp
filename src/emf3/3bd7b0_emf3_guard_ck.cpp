// Recovered from emf3.cpp: emf3_guard_ck at 0x3bd7b0, 440 bytes.
// big10 clean C

// Recovered from emf3.cpp: emf3_guard_ck at 0x3bd7b0. While the target is
// attacking (or for 20 frames after), an enemy that is the target's own
// target picks a guard move: close in (under 300) it switches to mode 48,
// otherwise a coin flip between modes 14 and 13. Returns 1 when it switched.

#ifndef RECOVERED_EMF3_GUARD_CK_CPP
#define RECOVERED_EMF3_GUARD_CK_CPP

#include "include/vu0.h"

struct EMF3_FREE {
    unsigned char _pad_0[8];
    float mDist;                   // +0x08
    short mGuard_time;             // +0x0c
    unsigned char _pad_e[0x14 - 0xe];
    unsigned char m14;             // +0x14
    unsigned char m15;             // +0x15
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char m16;             // +0x16
    unsigned char m17;             // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long m20;             // +0x20
    unsigned char _pad_28[0x514 - 0x28];
    classEMNPC_EX *m514;           // +0x514
    unsigned char _pad_518[0x739 - 0x518];
    unsigned char m739;            // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EMF3_FREE mFree;               // +0x9a0
};

extern int DAT_004ec270;

static inline void emf3_guard_mode_set(classEMNPC_EX *pEm, unsigned char mode)
{
    EMF3_FREE *pFree = &pEm->mFree;

    if (pFree->m14 != 1) {
        pFree->m15 = mode;
    } else {
        pFree->m15 = pEm->m16;
    }
    pFree->m14 = 1;
    pEm->m16 = mode;
    pEm->m17 = 0;
    pEm->m739 = 0;
}

unsigned char emf3_guard_ck(classEMNPC_EX *pEm)
{
    EMF3_FREE *pFree = &pEm->mFree;
    classEMNPC_EX *pEm2 = pEm->m514;

    if (!pEm2) {
        return 0;
    }
    if (pEm2->m20 & 0x80000000) {
        pFree->mGuard_time = 20;
    }
    if (pFree->mGuard_time) {
        pFree->mGuard_time--;
        if (pEm2->m514 == pEm) {
            if (pEm->m16 == 48 || pEm->m16 == 14 || pEm->m16 == 13) {
                pFree->mGuard_time = 0;
                return 0;
            }
            if (pFree->mDist < 300.0f) {
                emf3_guard_mode_set(pEm, 48);
            } else if ((DAT_004ec270 = ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5) & 1) {
                emf3_guard_mode_set(pEm, 14);
            } else {
                emf3_guard_mode_set(pEm, 13);
            }
            return 1;
        }
        pFree->mGuard_time = 0;
    }
    return 0;
}

#endif
