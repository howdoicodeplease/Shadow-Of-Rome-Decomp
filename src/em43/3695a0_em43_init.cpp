// Recovered from em43.cpp: em43_init at 0x3695a0, 2116 bytes.
// em43_init
// Built with tu_build_function.py: em43_parent_ck (0x364230) is defined here
// as a static callee so MWCC keeps the free pointer in a3 across the call.

#ifndef RECOVERED_EM43_INIT_CPP
#define RECOVERED_EM43_INIT_CPP

#include "include/vu0.h"

class classEMNPC_CORE {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x02
    unsigned char _pad_3[0x19 - 3];
    unsigned char mFree1;          // +0x19
    unsigned char mFree2;          // +0x1a
    unsigned char _pad_1b[0x90 - 0x1b];
    sceVu0FVECTOR mPos;            // +0x90
};

class classWEAPON {
public:
    unsigned char _pad_0[0x382];
    short mLife_max;               // +0x382
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *pNext;
    classEMNPC_CORE *pWork;
};

struct EM43_FREE {
    sceVu0FVECTOR target;          // +0x00
    classEMNPC_CORE *pParent;      // +0x10
    unsigned char pad1[0x1c - 0x14];
    float spd;                     // +0x1c
    unsigned char pad2[0x28 - 0x20];
    float low_height;              // +0x28
    float radius;                  // +0x2c
    short angle;                   // +0x30
    short rot_spd;                 // +0x32
    unsigned char pad3[0x36 - 0x34];
    short m36;                     // +0x36
    short m38;                     // +0x38
    short m3a;                     // +0x3a
    unsigned char pad3c[0x3d - 0x3c];
    unsigned char height_lv;       // +0x3d
    signed char bird_no;           // +0x3e
    unsigned char pad3f[0x41 - 0x3f];
    unsigned char m41;             // +0x41
    unsigned char pad42[0x43 - 0x42];
    unsigned char m43;             // +0x43
    unsigned char turn_side;       // +0x44
    unsigned char m45;             // +0x45
    unsigned char m46;             // +0x46
    unsigned char m47;             // +0x47
    unsigned char m48;             // +0x48
    unsigned char pad49[0x52 - 0x49];
    unsigned char m52;             // +0x52
    unsigned char pad53[0x60 - 0x53];
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x10];
    unsigned char m10;             // +0x10
    unsigned char mSub_type;       // +0x11
    unsigned char _pad_12[0x16 - 0x12];
    unsigned char m16;             // +0x16
    unsigned char _pad_17[0x90 - 0x17];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char pad0d[0x4c8 - 0xa0];
    unsigned char m4c8;            // +0x4c8
    unsigned char pad4c9[0x514 - 0x4c9];
    classEMNPC_CORE *mpTarget;     // +0x514
    unsigned char pad518[0x730 - 0x518];
    signed char mAdj_off_flag;     // +0x730
    unsigned char pad731[0x738 - 0x731];
    unsigned char mEmnpc_rno0;     // +0x738
    unsigned char mEmnpc_rno1;     // +0x739
    unsigned char mEmnpc_rno2;     // +0x73a
    unsigned char mEmnpc_rno3;     // +0x73b
    unsigned char pad73c[0x9a0 - 0x73c];
    signed char mEmnpc_free[96];   // +0x9a0
};

extern WORK_MAN_LIST *DAT_004e69f0;
extern int DAT_004e69e0;
extern float DAT_004272f0[64];
extern classEMNPC_CORE *DAT_004e6e60;
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" WORK_MAN_LIST *list_search(void *, unsigned char, unsigned char, unsigned char, WORK_MAN_LIST *);
extern "C" classWEAPON *weapon_equip(classEMNPC_EX *, int, int, int, int, void *, int);
extern "C" int life_set(classWEAPON *, int, int);

static signed char em43_parent_ck(classEMNPC_EX *pEm)
{
    unsigned char i, i_st, i_end;
    classEMNPC_CORE *pParent = ((EM43_FREE *)pEm->mEmnpc_free)->pParent;
    switch (pEm->mSub_type) {
    case 0: i_st = 0; i_end = 3; break;
    case 1: i_st = 3; i_end = 4; break;
    case 2: i_st = 4; i_end = 5; break;
    }
    if (pParent == 0)
        goto ret;
    for (i = i_st; i < i_end; i++) {
        if ((((unsigned char)(pParent->mFree1 >> i)) & 1) == 0)
            return (signed char)i;
    }
ret:
    return -1;
}

inline unsigned char bow_num_get(void)
{
    WORK_MAN_LIST *pList = DAT_004e69f0;
    unsigned char num = 0;
    while (pList) {
        if (pList->pWork->mId == 9) num++;
        pList = pList->pNext;
    }
    return num;
}

inline void rno_set(classEMNPC_EX *pEm, unsigned char no)
{
    EM43_FREE *pFree = (EM43_FREE *)pEm->mEmnpc_free;
    if (pFree->m46 != 1) pFree->m47 = no;
    else pFree->m47 = pEm->m16;
    pFree->m46 = 1;
    pFree->m45 = 0;
    pEm->mEmnpc_rno0 = no;
    pEm->mEmnpc_rno1 = 0;
    pEm->mEmnpc_rno2 = 0;
    pEm->mEmnpc_rno3 = 0;
}

void em43_init(classEMNPC_EX * pEm)
{
    EM43_FREE * pFree;
    WORK_MAN_LIST * pList;
    classWEAPON * pWep;

    pFree = (EM43_FREE *)pEm->mEmnpc_free;
    pEm->mAdj_off_flag |= 4;
    pList = list_search(&DAT_004e69e0, 2, 46, 0, 0);
    if (pList) {
        pFree->pParent = pList->pWork;
        pEm->mPos[1] = 300.0f + pFree->pParent->mPos[1] + 30.0f * DAT_004272f0[RAND_STEP() & 0x3f];
        sceVu0CopyVector(pFree->target, pFree->pParent->mPos);
    } else {
        pFree->pParent = 0;
        pFree->target[0] = 0.0f;
        pFree->target[1] = 0.0f;
        pFree->target[2] = 0.0f;
        pFree->target[3] = 1.0f;
    }
    pFree->height_lv = 2;
    pFree->rot_spd = 0;
    pFree->m36 = 0;
    pFree->turn_side = 0;
    pFree->radius = 400.0f;
    pFree->spd = 0.0f;
    pFree->low_height = 120.0f;
    pFree->m41 = 0;
    pFree->m43 = 0;
    pFree->m52 = 0;
    if (pFree->pParent) {
        EM43_FREE *pF = (EM43_FREE *)pEm->mEmnpc_free;
        unsigned char no = em43_parent_ck(pEm);
        if (no > -1) {
            classEMNPC_CORE *pP = pF->pParent;
            pF->bird_no = no;
            pP->mFree1 |= (unsigned char)(1 << no);
        }
    }
    switch (pEm->mSub_type) {
    case 0:
    case 3:
        pFree->m48 = 1;
        pFree->m45 = 1;
        pFree->m3a = RAND_STEP() % 800 + 300;
        pFree->m38 = RAND_STEP() % 300 + 240;
        if (pFree->pParent) {
            pEm->mPos[1] = 300.0f + pFree->pParent->mPos[1] + 30.0f * DAT_004272f0[RAND_STEP() & 0x3f];
            if (pFree->bird_no > -1) pFree->angle = pFree->bird_no * 1360;
            rno_set(pEm, 0);
        } else {
            pFree->angle = RAND_STEP() & 0xfff;
            pEm->mpTarget = DAT_004e6e60;
            rno_set(pEm, 1);
        }
        break;
    case 1:
        pFree->m48 = 2;
        pFree->m45 = 1;
        pFree->m38 = 480;
        if (pFree->pParent) {
            pEm->mPos[1] = 300.0f + pFree->pParent->mPos[1] + 30.0f * DAT_004272f0[RAND_STEP() & 0x3f];
            pWep = weapon_equip(pEm, 9, 0, 0, 0, 0, -1);
            if (bow_num_get() >= 3 && pWep) life_set(pWep, 1, pWep->mLife_max / 5);
        } else {
            pFree->angle = RAND_STEP() & 0xfff;
            pWep = weapon_equip(pEm, 9, 0, 0, 0, 0, -1);
            if (bow_num_get() > 5 && pWep) life_set(pWep, 1, pWep->mLife_max / 5);
        }
        rno_set(pEm, 7);
        break;
    case 2:
        pFree->m48 = 3;
        pFree->m45 = 1;
        pFree->target[0] = 8000.0f;
        pFree->target[1] = 8000.0f;
        pFree->target[2] = 8000.0f;
        pFree->target[3] = 1.0f;
        rno_set(pEm, 2);
        pFree->m38 = 480;
        if (pFree->pParent) {
            if (pFree->pParent->mFree2 & 2) {
                weapon_equip(pEm, 218, 0, 0, 1, 0, -1);
                rno_set(pEm, 8);
                pFree->pParent->mFree2 &= ~2;
                pFree->m38 = 0;
            } else {
                pWep = weapon_equip(pEm, 9, 0, 0, 0, 0, -1);
                if (bow_num_get() > 3 && pWep) life_set(pWep, 1, pWep->mLife_max / 5);
                rno_set(pEm, 7);
            }
        }
        break;
    }
    if (pEm->m10) rno_set(pEm, 3);
    pEm->m4c8 = 1;
}

#endif
