// Recovered from om54.cpp: om54_wait at 0x3f0cc0, 512 bytes.
// om54_wait

#ifndef RECOVERED_OM54_WAIT_CPP
#define RECOVERED_OM54_WAIT_CPP

// Recovered from om54.cpp: om54_wait at 0x3f0cc0, 512 bytes. Object 54 (a
// training dummy) waiting to be knocked down. It rates how hard its target
// is moving across the ground this frame (0 below 4 units, then 1, 2 or 3
// at 12 and 20). Any movement breaks it: it sets its break flag in the
// story flags, tells the controller, plays the break sounds, goes to the
// broken state and sets the break effect 100 units above it.

#include "include/vu0.h"

class classEFFECT;

class classOBJ {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
    sceVu0FVECTOR mOld_pos;        // +0xa0
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;           // +0x14
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char _pad_18[3];
    unsigned char mFree3;          // +0x1b
    unsigned char _pad_1c[0x90 - 0x1c];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x28c - 0xa0];
    unsigned int mDisp_flag;       // +0x28c
    unsigned char _pad_290[0x2a8 - 0x290];
    classOBJ * mpTarget;           // +0x2a8
    unsigned char _pad_2ac[0x6b0 - 0x2ac];
    unsigned short mBreak_flag;    // +0x6b0
};

extern unsigned int DAT_00552264[];

extern "C" float sqrtf(float);
extern "C" void ctrl02_kakashi_break(void);
extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);
extern "C" classEFFECT * Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);

// How hard the target moved across the ground this frame, 0 to 3.
inline int om54_hit_level(classOM * pOm)
{
    classOBJ * pObj = pOm->mpTarget;
    float dist;

    if (!pObj) {
        return 0;
    }
    dist = sqrtf((pObj->mPos[0] - pObj->mOld_pos[0]) * (pObj->mPos[0] - pObj->mOld_pos[0])
               + (pObj->mPos[2] - pObj->mOld_pos[2]) * (pObj->mPos[2] - pObj->mOld_pos[2]));
    if (dist < 4.0f) {
        return 0;
    }
    if (dist < 12.0f) {
        return 1;
    }
    if (dist < 20.0f) {
        return 2;
    }
    return 3;
}

inline void story_flag_set(unsigned int no)
{
    DAT_00552264[no >> 5] |= 1 << (no & 0x1f);
}

void om54_wait(classOM * pOm)
{
    sceVu0FVECTOR pos;

    switch (pOm->mRno3) {
    case 0:
        if ((pOm->mFree3 = om54_hit_level(pOm))) {
            if (pOm->mBreak_flag) {
                story_flag_set(pOm->mBreak_flag);
            }
            ctrl02_kakashi_break();
            se_call(0x540b00, pOm, pOm->mPos, 0, 0, 0);
            se_call(0x130a0b00, pOm, pOm->mPos, 0, 0, 0);
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 2;
            pOm->mRno3 = 0;
            se_call(0x13a0b00, pOm, pOm->mPos, 0, 0, 0);
            pOm->mDisp_flag |= 1;
            pos[0] = pOm->mPos[0];
            pos[1] = 100.0f + pOm->mPos[1];
            pos[2] = pOm->mPos[2];
            pos[3] = 1.0f;
            Set_all_tbl_efc_pos(42, 2048, pos);
        }
        break;
    case 1:
        break;
    }
}

#endif
