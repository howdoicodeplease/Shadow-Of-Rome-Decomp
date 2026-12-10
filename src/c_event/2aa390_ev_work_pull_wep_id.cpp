// Recovered from c_event.cpp: ev_work_pull_wep_id at 0x2aa390, 508 bytes.
// big10 clean C

// Recovered from c_event.cpp: classEVENT::ev_work_pull_wep_id at 0x2aa390.
// Event script op: creates a weapon work held by a parent work. Some weapon
// ids are swapped or skipped for the current player character, and the
// 193..197/207 family is replaced by a stronger weapon past level 100.
// Kind 0 and 10 also record the weapon id on the parent.

#ifndef RECOVERED_EV_WORK_PULL_WEP_ID_CPP
#define RECOVERED_EV_WORK_PULL_WEP_ID_CPP

#include "include/vu0.h"

struct PL_STATUS {
    unsigned short mChar;           // +0x00
    unsigned char _pad_2[0x7c - 2];
    unsigned char mWep_id;          // +0x7c
};

struct WORK {
    unsigned char _pad_0[0x18];
    unsigned char m18;              // +0x18
    unsigned char mKind;            // +0x19
    unsigned char _pad_1a[0x384 - 0x1a];
    WORK *pParent;                  // +0x384
    unsigned char _pad_388[0x6a4 - 0x388];
    unsigned char mWep_id_lh;       // +0x6a4
    unsigned char _pad_6a5;
    unsigned char mWep_id_rh;       // +0x6a6
};

class classWORK_MAN {
public:
    WORK *malloc(unsigned int, unsigned int, unsigned int, unsigned int);
};

extern classWORK_MAN DAT_004e69e0;
extern PL_STATUS DAT_004be338;

class classEVENT {
public:
    int ev_work_pull_wep_id();
    char pad0[0x284];
    unsigned int m284;
    char pad1[0x28a - 0x288];
    short mLevel;                   // +0x28a
    char pad1b[0x2b0 - 0x28c];
    unsigned char *mp2b0;
    char pad2[0x2b8 - 0x2b4];
    WORK *mpCurrent_work;
    char pad3[0x2be - 0x2bc];
    unsigned char m2be;
    char pad4[0x2c0 - 0x2bf];
    WORK *mpWork[64];
};

int classEVENT::ev_work_pull_wep_id()
{
    PL_STATUS *pPl = &DAT_004be338;
    WORK *pObj;
    WORK *pParent;
    unsigned char idx;
    unsigned char id;
    unsigned char p_idx;
    unsigned char kind;

    mp2b0++;
    idx = *mp2b0++;
    id = *mp2b0++;
    p_idx = *mp2b0++;
    kind = *mp2b0++;
    mpCurrent_work = 0;
    pParent = mpWork[p_idx];
    if (id == 114) {
        if (pPl->mChar == 0 || pPl->mChar == 4) {
            goto end;
        }
    } else if (id == 113) {
        if (pPl->mChar == 0) {
            goto end;
        }
        if (pPl->mChar == 4) {
            id = 112;
        }
    } else if (id == 117) {
        if (pPl->mChar == 0) {
            goto end;
        }
        if (pPl->mChar == 4) {
            id = 116;
        }
    }
    if ((unsigned int)(id - 193) <= 4 || id == 207) {
        if (pPl->mChar == 23) {
            goto end;
        }
        kind = 12;
        if (mLevel >= 100) {
            id = pPl->mWep_id;
        } else if (id != 195) {
            id = 193;
        }
    }
    if ((m284 & 0x802) == 0 && mpWork[idx] != (WORK *)-1) {
        m2be++;
        pObj = DAT_004e69e0.malloc(4, id, 0, 0);
        mpWork[idx] = pObj;
        mpCurrent_work = pObj;
        pObj->pParent = pParent;
        pObj->m18 = 2;
        pObj->mKind = kind;
        if (kind == 0) {
            pParent->mWep_id_rh = id;
        }
        if (kind == 10) {
            pParent->mWep_id_lh = id;
        }
    }
end:
    return 1;
}

#endif
