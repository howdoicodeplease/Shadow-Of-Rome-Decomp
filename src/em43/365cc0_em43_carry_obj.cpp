// Recovered from em43.cpp: em43_carry_obj at 0x365cc0, 1064 bytes.
// em43_carry_obj

#ifndef RECOVERED_EM43_CARRY_OBJ_CPP
#define RECOVERED_EM43_CARRY_OBJ_CPP

#include "include/vu0.h"

class classMOTION_SPLINE;

class classEMNPC_CORE {
public:
    unsigned char pad0[0x1a];
    unsigned char mFlag1a;
    unsigned char pad1[0x90 - 0x1b];
    sceVu0FVECTOR mPos;
};

class classMOTION_BASE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

struct EM43_FREE {
    sceVu0FVECTOR target;
    classEMNPC_CORE *pParent;
    unsigned char pad1[0x18 - 0x14];
    float dist;
    float rate;
    unsigned char pad2[0x24 - 0x20];
    float height;
    unsigned char pad2b[0x38 - 0x28];
    short wait;
    unsigned char pad2c[0x40 - 0x3a];
    unsigned char mode;
    unsigned char pad2d[0x45 - 0x41];
    unsigned char action_flag;
    unsigned char old_rno1;
    unsigned char old_rno2;
    unsigned char pad3[0x60 - 0x48];
};

class classEMNPC_EX {
public:
    unsigned char pad0[0x11];
    unsigned char mSub_type;
    unsigned char pad0a[0x16 - 0x12];
    unsigned char mRno2;
    unsigned char pad0b[0x20 - 0x17];
    unsigned long mCondition;
    unsigned char pad0c[0x90 - 0x28];
    sceVu0FVECTOR mPos;
    unsigned char pad0d[0xb2 - 0xa0];
    short mDir_y;
    unsigned char pad0e[0x21c - 0xb4];
    classMOTION_BASE *mpMotion;
    unsigned char pad0f[0x270 - 0x220];
    short mTimer0;
    unsigned char pad1[0x514 - 0x272];
    classEMNPC_CORE *mpTarget;
    unsigned char pad1a[0x51c - 0x518];
    void *mpWeapon;
    void *mpWeapon2;
    unsigned char pad1b[0x730 - 0x524];
    signed char mAdj_off_flag;
    unsigned char pad2[0x738 - 0x731];
    unsigned char mEmnpc_rno0;
    unsigned char mEmnpc_rno1;
    unsigned char mEmnpc_rno2;
    unsigned char mEmnpc_rno3;
    unsigned char pad3[0x9a0 - 0x73c];
    signed char mEmnpc_free[96];
};

extern classEMNPC_CORE *DAT_004e6e60;
extern int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

extern "C" unsigned int attr_get(classMOTION_SPLINE *, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" float sqrtf(float);
extern "C" float FUN_0011f840(float, float);
extern "C" short Dir_move_slowdown(short *, short, short, short);

unsigned char em43_carry_obj(classEMNPC_EX *pEm)
{
    EM43_FREE *pFree = (EM43_FREE *)pEm->mEmnpc_free;
    classEMNPC_CORE *pParent = pFree->pParent;
    short tgt_dir;

    attr_get((classMOTION_SPLINE *)pEm->mpMotion, 0);
    pEm->mAdj_off_flag |= 4;
    pFree->mode = 7;
    if (pEm->mpWeapon == 0 && pEm->mpWeapon2 == 0) return 1;
    switch (pEm->mEmnpc_rno1) {
    case 0:
        pFree->rate = 0.5f;
        pEm->mpTarget = DAT_004e6e60;
        pEm->mCondition |= 2;
        pEm->mpMotion->set(0x1e10, 64);
        frame_add_set((classMOTION_SPLINE *)pEm->mpMotion, 256, 0);
        pEm->mTimer0 = 0;
        pEm->mEmnpc_rno1++;
        break;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(0xa10, 64);
        }
        if (pEm->mpTarget == 0) break;
        if (pEm->mTimer0 != 0) {
            if (pParent && (pParent->mFlag1a & 2) && pEm->mSub_type == 2
                && pEm->mPos[1] <= pFree->height + 280.0f && pEm->mpWeapon) {
                EM43_FREE *pFree2 = (EM43_FREE *)pEm->mEmnpc_free;
                if (((EM43_FREE *)pEm->mEmnpc_free)->old_rno1 != 1)
                    pFree2->old_rno2 = 9;
                else
                    pFree2->old_rno2 = pEm->mRno2;
                pFree2->old_rno1 = 1;
                pFree2->action_flag = 0;
                pEm->mEmnpc_rno0 = 9;
                pEm->mEmnpc_rno1 = 0;
                pEm->mEmnpc_rno2 = 0;
                pEm->mEmnpc_rno3 = 0;
                return 0;
            }
            sceVu0CopyVector(pFree->target, pEm->mpTarget->mPos);
            pFree->dist = sqrtf((pFree->target[0] - pEm->mPos[0]) * (pFree->target[0] - pEm->mPos[0])
                              + (pFree->target[2] - pEm->mPos[2]) * (pFree->target[2] - pEm->mPos[2]));
            if (pFree->dist > 550.0f) {
                pFree->target[1] += 270.0f;
            } else {
                pFree->target[1] += 240.0f;
                if (pFree->wait == 0 && pEm->mPos[1] <= pFree->height + 280.0f) {
                    EM43_FREE *pFree2 = (EM43_FREE *)pEm->mEmnpc_free;
                    if (((EM43_FREE *)pEm->mEmnpc_free)->old_rno1 != 1)
                        pFree2->old_rno2 = 9;
                    else
                        pFree2->old_rno2 = pEm->mRno2;
                    pFree2->old_rno1 = 1;
                    pFree2->action_flag = 0;
                    pEm->mEmnpc_rno0 = 9;
                    pEm->mEmnpc_rno1 = 0;
                    pEm->mEmnpc_rno2 = 0;
                    pEm->mEmnpc_rno3 = 0;
                    pFree->wait = (unsigned int)RAND_STEP() % 300 + 600;
                    return 0;
                }
            }
            pEm->mTimer0 = (unsigned int)RAND_STEP() % 5 + 5;
        } else {
            pEm->mTimer0--;
        }
        if (pFree->dist > 500.0f) {
            tgt_dir = (short)(FUN_0011f840(pEm->mpTarget->mPos[0] - pEm->mPos[0], pEm->mpTarget->mPos[2] - pEm->mPos[2]) * 651.8986f);
            tgt_dir &= 0xfff;
            Dir_move_slowdown(&pEm->mDir_y, tgt_dir, 5, 32);
        }
        break;
    }
    return 0;
}

#endif
