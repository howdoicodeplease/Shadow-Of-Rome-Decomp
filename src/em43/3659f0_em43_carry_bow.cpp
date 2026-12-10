// Recovered from em43.cpp: em43_carry_bow at 0x3659f0, 708 bytes.
// em43_carry_bow

#ifndef RECOVERED_EM43_CARRY_BOW_CPP
#define RECOVERED_EM43_CARRY_BOW_CPP

#include "include/vu0.h"

class classEMNPC_CORE {
public:
    unsigned char pad0[0x90];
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
    unsigned char pad2[0x45 - 0x1c];
    unsigned char action_flag;
    unsigned char old_rno1;
    unsigned char old_rno2;
    unsigned char pad3[0x60 - 0x48];
};

class classEMNPC_EX {
public:
    unsigned char pad0[0x16];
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
    unsigned char pad1[0x738 - 0x272];
    unsigned char mEmnpc_rno0;
    unsigned char mEmnpc_rno1;
    unsigned char mEmnpc_rno2;
    unsigned char mEmnpc_rno3;
    unsigned char pad3[0x9a0 - 0x73c];
    signed char mEmnpc_free[96];
};

extern float Em43_supply_point[3][4];

extern "C" float sqrtf(float);
extern "C" float FUN_0011f840(float, float);
extern "C" short Dir_move_slowdown(short *, short, short, short);

unsigned char em43_carry_bow(classEMNPC_EX *pEm)
{
    EM43_FREE *pFree = (EM43_FREE *)pEm->mEmnpc_free;
    float dist;
    short tgt_dir;
    unsigned char point_no = 0;
    unsigned char result;
    int i;

    pEm->mCondition |= 2;
    float dist_min = 10000.0f;
    switch (pEm->mEmnpc_rno1) {
    case 0:
        pEm->mTimer0 = 0;
        pEm->mpMotion->set(0x1e10, 64);
        pEm->mEmnpc_rno1++;
        break;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(0xa10, 64);
        }
        result = 0;
        if (pEm->mTimer0 == 0) {
            if (pFree->pParent) {
                for (i = 0; i < 3; i++) {
                    float dx = Em43_supply_point[i][0] - pFree->pParent->mPos[0];
                    float dz = Em43_supply_point[i][2] - pFree->pParent->mPos[2];
                    dist = sqrtf(dx * dx + dz * dz);
                    if (dist < dist_min) {
                        dist_min = dist;
                        point_no = i;
                    }
                }
            }
            sceVu0CopyVector(pFree->target, Em43_supply_point[point_no]);
            pFree->dist = sqrtf((pFree->target[0] - pEm->mPos[0]) * (pFree->target[0] - pEm->mPos[0])
                              + (pFree->target[2] - pEm->mPos[2]) * (pFree->target[2] - pEm->mPos[2]));
            pEm->mTimer0 = 10;
            if (pFree->dist < 250.0f) result = 1;
        } else {
            pEm->mTimer0--;
        }
        if (result) {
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
        tgt_dir = (short)(FUN_0011f840(pFree->target[0] - pEm->mPos[0], pFree->target[2] - pEm->mPos[2]) * 651.8986f);
        tgt_dir &= 0xfff;
        Dir_move_slowdown(&pEm->mDir_y, tgt_dir, 2, 32);
        break;
    }
    return 0;
}

#endif
