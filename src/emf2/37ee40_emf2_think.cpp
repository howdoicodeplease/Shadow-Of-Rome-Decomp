// Recovered from emf2.cpp: emf2_think at 0x37ee40, 2616 bytes.

// Recovered from emf2.cpp: emf2_think at 0x37ee40, 2616 bytes.
// emf2 picks its next action: the low-life special once, a queued guard
// break, searching when the player is out of sight, and otherwise an action
// drawn from the table for the distance band, with avoid and turn-around
// overrides.

#ifndef RECOVERED_EMF2_THINK_CPP
#define RECOVERED_EMF2_THINK_CPP

#include "include/vu0.h"

class classWORK_MAN;
class classWEAPON;

struct MODEL_WORK {
    unsigned char _pad_0[0x30];
    float mPos[4];                      // +0x30
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;           // +0x20
    unsigned long mCondition2;          // +0x28
    unsigned long mCondition3;          // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                      // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                       // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    MODEL_WORK *mpModel;                // +0xe0
    unsigned char _pad_e4[0x380 - 0xe4];
    short mLife_max;                    // +0x380
    short mLife;                        // +0x382
    unsigned char _pad_384[0x51c - 0x384];
    classWEAPON *mpWeapon[2];           // +0x51c
    unsigned char _pad_524[0x738 - 0x524];
    unsigned int mEmnpc_rno;            // +0x738
};

struct EMF2_FREE {
    unsigned int mRno_old;              // +0x00
    unsigned char _pad_4[4];
    unsigned char m8;                   // +0x08
    unsigned char mThink_no;            // +0x09
    unsigned char ma;                   // +0x0a
    unsigned char mb;                   // +0x0b
    unsigned char mc;                   // +0x0c
    unsigned char _pad_d[3];
    float mDist;                        // +0x10
    short mDir;                         // +0x14
    short mDir_diff;                    // +0x16
};

extern EMF2_FREE *DAT_004b1ee8 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern unsigned char DAT_00473860[32];
extern unsigned char DAT_00473880[32];
extern unsigned char DAT_004738a0[32];
extern unsigned char DAT_004738c0[32];
extern unsigned char DAT_004738e0[32];
extern unsigned char DAT_00473900[32];
extern unsigned int DAT_005233a4;
extern unsigned char DAT_0052323f;

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 =     ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

// Far band: the seed is read on its own first (volatile access, same lw), so
// it is loaded before the hoisted 0x873ca9e5 constant as in retail.
#define RAND_FROM(s) (DAT_004ec270 = (((s) << 1) + ((s) >> 31) + 1) ^ 0x873ca9e5u)

extern "C" classEMNPC_CORE *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int pos_location_info_calc(classEMNPC_CORE *, float *, float *, short *, short *);
extern "C" int em_sight_check(classEMNPC_CORE *, float *, int, float *, float, int, int, int, unsigned char);
extern "C" int Dir_ck(short, short, short);
extern "C" int emf2_avoid_check(classEMNPC_CORE *);

static inline int back_check(classEMNPC_CORE *pEm)
{
    if (DAT_004b1ee8->mDist < 100.0f && !Dir_ck(pEm->mRot_y, DAT_004b1ee8->mDir, 1024)) {
        return 1;
    }
    return 0;
}

static inline void avoid_set(classEMNPC_CORE *pEm)
{
    if (!DAT_004b1ee8->mc) {
        DAT_004b1ee8->mThink_no = 40;
        pEm->mEmnpc_rno = 0x1001;
    } else {
        DAT_004b1ee8->mThink_no = 41;
        pEm->mEmnpc_rno = 0x1101;
    }
}

void emf2_think(classEMNPC_CORE *pEm)
{
    classEMNPC_CORE *pPl;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    DAT_004b1ee8->mRno_old = pEm->mEmnpc_rno;
    if (!(DAT_005233a4 & 0x4000)) {
        DAT_005233a4 |= 0x4000;
        DAT_0052323f = 3;
    }
    pos_location_info_calc(pEm, pPl->mPos, &DAT_004b1ee8->mDist, &DAT_004b1ee8->mDir, &DAT_004b1ee8->mDir_diff);
    if (DAT_004b1ee8->m8) {
        return;
    }
    if (!DAT_004b1ee8->mc && pEm->mLife * 100 / pEm->mLife_max <= 50) {
        DAT_004b1ee8->mc = 1;
        DAT_004b1ee8->mThink_no = 48;
        pEm->mEmnpc_rno = 2;
        return;
    }
    if (DAT_004b1ee8->mb) {
        DAT_004b1ee8->mb = 0;
        DAT_004b1ee8->mThink_no = 41;
        pEm->mEmnpc_rno = 0x1101;
        return;
    }
    if (!em_sight_check(pEm, pEm->mpModel->mPos, pEm->mRot_y, pPl->mpModel->mPos, 5000.0f, 512, 1024, 0, 0)
        && !DAT_004b1ee8->ma) {
        DAT_004b1ee8->mThink_no = 1;
        pEm->mEmnpc_rno = 0x100;
        return;
    }
    if (!DAT_004b1ee8->mc) {
        if (DAT_004b1ee8->mDist < 300.0f) {
            DAT_004b1ee8->mThink_no = DAT_00473860[RAND_STEP() & 0x1f];
        } else if (DAT_004b1ee8->mDist < 500.0f) {
            DAT_004b1ee8->mThink_no = DAT_00473880[RAND_STEP() & 0x1f];
        } else {
            unsigned int seed = *(volatile unsigned int *)&DAT_004ec270;
            DAT_004b1ee8->mThink_no = DAT_004738a0[RAND_FROM(seed) & 0x1f];
        }
        if (back_check(pEm)) {
            DAT_004b1ee8->mThink_no = 40;
            pEm->mEmnpc_rno = 0x1001;
        } else if (emf2_avoid_check(pEm)) {
            if (pPl->mCondition & 0x400000000UL) {
                avoid_set(pEm);
            } else {
                switch (RAND_STEP() % 3) {
                case 0:
                    DAT_004b1ee8->mThink_no = 31;
                    break;
                case 1:
                    DAT_004b1ee8->mThink_no = 30;
                    break;
                case 2:
                    DAT_004b1ee8->mThink_no = 29;
                    break;
                }
            }
        }
    } else {
        if (DAT_004b1ee8->mDist < 300.0f) {
            DAT_004b1ee8->mThink_no = DAT_004738c0[RAND_STEP() & 0x1f];
        } else if (DAT_004b1ee8->mDist < 500.0f) {
            DAT_004b1ee8->mThink_no = DAT_004738e0[RAND_STEP() & 0x1f];
        } else {
            unsigned int seed = *(volatile unsigned int *)&DAT_004ec270;
            DAT_004b1ee8->mThink_no = DAT_00473900[RAND_FROM(seed) & 0x1f];
        }
        if (back_check(pEm)) {
            DAT_004b1ee8->mThink_no = 41;
            pEm->mEmnpc_rno = 0x1101;
        } else if (emf2_avoid_check(pEm)) {
            if (pPl->mCondition & 0x400000000UL) {
                avoid_set(pEm);
            } else {
                switch (RAND_STEP() % 3) {
                case 0:
                    DAT_004b1ee8->mThink_no = 31;
                    break;
                case 1:
                    DAT_004b1ee8->mThink_no = 30;
                    break;
                case 2:
                    DAT_004b1ee8->mThink_no = 29;
                    break;
                }
            }
        }
    }
    if ((DAT_004b1ee8->mThink_no & 0xf0) == 32) {
        if (pPl->mCondition3 & 8) {
            DAT_004b1ee8->mThink_no = 0;
        }
        if (!pPl->mpWeapon[0] && !pPl->mpWeapon[1] && (RAND_STEP() & 3)) {
            DAT_004b1ee8->mThink_no = 0;
        }
    }
    switch (DAT_004b1ee8->mThink_no) {
    case 0:
        pEm->mEmnpc_rno = 0;
        break;
    case 3:
        pEm->mEmnpc_rno = 0x500;
        break;
    case 16:
        pEm->mEmnpc_rno = 0x200;
        break;
    case 17:
        pEm->mEmnpc_rno = 0x10200;
        break;
    case 18:
        pEm->mEmnpc_rno = 0x20200;
        break;
    case 19:
        pEm->mEmnpc_rno = 0x30200;
        break;
    case 20:
        pEm->mEmnpc_rno = 0xa00;
        break;
    case 21:
        pEm->mEmnpc_rno = 0x10a00;
        break;
    case 22:
        pEm->mEmnpc_rno = 0x20a00;
        break;
    case 23:
        pEm->mEmnpc_rno = 0x30a00;
        break;
    case 24:
        pEm->mEmnpc_rno = 0x300;
        break;
    case 25:
        pEm->mEmnpc_rno = 0x10300;
        break;
    case 26:
        pEm->mEmnpc_rno = 0x20300;
        break;
    case 27:
        pEm->mEmnpc_rno = 0x30300;
        break;
    case 29:
        pEm->mEmnpc_rno = 0x10600;
        break;
    case 30:
        pEm->mEmnpc_rno = 0x20600;
        break;
    case 31:
        pEm->mEmnpc_rno = 0x30600;
        break;
    case 32:
        pEm->mEmnpc_rno = 1;
        break;
    case 33:
        pEm->mEmnpc_rno = 0x101;
        break;
    case 34:
        pEm->mEmnpc_rno = 0x201;
        break;
    case 35:
        pEm->mEmnpc_rno = 0x301;
        break;
    case 36:
        pEm->mEmnpc_rno = 0x401;
        break;
    case 37:
        pEm->mEmnpc_rno = 0x501;
        break;
    case 40:
        pEm->mEmnpc_rno = 0x1001;
        break;
    case 41:
        pEm->mEmnpc_rno = 0x1101;
        break;
    case 42:
        pEm->mEmnpc_rno = 0x1201;
        break;
    case 44:
        pEm->mEmnpc_rno = 0x1401;
        break;
    case 48:
        pEm->mEmnpc_rno = 2;
        break;
    case 45:
        pEm->mEmnpc_rno = 0x102;
        break;
    case 52:
        pEm->mEmnpc_rno = 0x402;
        break;
    case 8:
        pEm->mEmnpc_rno = 0x800;
        break;
    case 10:
        pEm->mEmnpc_rno = 0xb00;
        break;
    case 2:
        pEm->mEmnpc_rno = 0x400;
        break;
    }
}

#endif
