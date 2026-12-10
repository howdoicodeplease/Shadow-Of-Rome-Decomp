// Recovered from em2e.cpp: em2e_fall at 0x370020, 932 bytes.

#ifndef RECOVERED_EM2E_FALL_CPP
#define RECOVERED_EM2E_FALL_CPP

// Recovered from em2e.cpp: em2e_fall at 0x370020, 932 bytes.
// Enemy 2e falls (from its pole or after a hit). The first frame starts the
// damage motion (a plain fall when not hit by a special attack, otherwise a
// knock-down chosen by the current motion), and when a jump pole stands
// within 100 units it is pushed 100 units out from the pole along the line
// from the pole to it. Each frame after that it falls (speed capped at 28),
// lands on the floor when it is within 30 units, and when the damage motion
// ends it either recovers or, if it was a real hit, dies.

#include "include/vu0.h"

class classOBJ_MODEL;
class classADJ_SCR_LINE;

class classOM {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

class classWORK_MAN {
public:
    classOBJ_MODEL *set_no_work_get(int type, unsigned int set_no);
};

class classMOTION_SPLINE {
public:
    unsigned char motion_no_get(unsigned int no);
};

struct EM2E_FREE {
    unsigned char _pad_0[0x28];
    unsigned char mAct;             // +0x28
    unsigned char _pad_29[4];
    signed char mPole_no2;          // +0x2d
    unsigned char _pad_2e[0x1e];
    unsigned char mHold;            // +0x4c
    signed char mPole_no;           // +0x4d
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x20];
    unsigned long mDamage_flag;     // +0x38
    unsigned char _pad_40[0x50];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x17c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x24];
    float mSpd_y;                   // +0x244
    unsigned char _pad_248[0x280];
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0x255];
    unsigned char mDie_flag;        // +0x71e
    unsigned char _pad_71f[0x1a];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x266];
    EM2E_FREE mFree;                // +0x9a0
};

extern unsigned int DAT_00473280[];
extern classWORK_MAN DAT_004e69e0;
extern float DAT_004232f0[];
extern classADJ_SCR_LINE DAT_004bd8c0;

extern "C" void Human_damage_set_prepare(classEMNPC_EX *);
extern "C" void com_damage_init(classEMNPC_EX *, int, int, int, int, signed char);
extern "C" signed char em2e_search_jump_pole(signed char, signed char, float *, unsigned char);
extern "C" float FUN_0011f840(float, float);
extern "C" int floor_check_pos(classADJ_SCR_LINE *, float *, float *);
extern "C" int com_damage_move(classEMNPC_EX *);
extern "C" void damage_quit(classEMNPC_EX *, int);
extern "C" void die_start(classEMNPC_EX *, int);
extern "C" float sqrtf(float);

static inline float Sin(short ang)
{
    return DAT_004232f0[ang & 0xfff];
}

static inline float Cos(short ang)
{
    return DAT_004232f0[(ang + 0x400) & 0xfff];
}

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

void em2e_fall(classEMNPC_EX * pEm)
{
    sceVu0FVECTOR pos;
    EM2E_FREE * pFree;
    classOM * pOm;
    signed char pole;
    short ang;
    float height;

    pEm->mEmnpc_rno1 = 1;
    pEm->mFree.mHold = 0;
    pFree = &pEm->mFree;
    switch (pEm->mRno2) {
    case 0:
        pFree->mAct = 6;
        if (!(pEm->mDamage_flag & 0x1400000000)) {
            Human_damage_set_prepare(pEm);
            com_damage_init(pEm, 9, 1, 0, 6, 0);
            pEm->mRno3 = 0;
        } else {
            switch (pEm->mpMotion->motion_no_get(0)) {
            case 143:
            case 133:
            case 134:
            case 117:
                com_damage_init(pEm, 10, 1, 0, 6, 0);
                break;
            default:
                com_damage_init(pEm, 10, 0, 0, 6, 0);
                break;
            }
            pEm->mRno3 = 1;
        }
        pole = em2e_search_jump_pole(pFree->mPole_no, pFree->mPole_no2, pEm->mPos, 1);
        if (pole >= 0) {
            float dx, dz;
            pOm = (classOM *)DAT_004e69e0.set_no_work_get(8, DAT_00473280[pole]);
            dx = pEm->mPos[0] - pOm->mPos[0];
            dz = pEm->mPos[2] - pOm->mPos[2];
            if (sqrtf(dx * dx + dz * dz) < 100.0f) {
                ang = (int)(FUN_0011f840(dx, dz) * 651.8986f);
                sceVu0CopyVector(pEm->mPos, pOm->mPos);
                pEm->mPos[0] = pEm->mPos[0] + 100.0f * Sin(ang);
                pEm->mPos[2] = pEm->mPos[2] + 100.0f * Cos(ang);
            }
        }
        pEm->mRno2++;
    case 1:
        if (pEm->mSpd_y < -28.0f) {
            pEm->mSpd_y = -28.0f;
        }
        Vu0CopyVector(pos, pEm->mPos);
        pos[1] = pos[1] + (ABS(pEm->mSpd_y) + 10.0f);
        floor_check_pos(&DAT_004bd8c0, pos, &height);
        if (ABS(pEm->mPos[1] - height) < 30.0f) {
            pEm->mPos[1] = height;
            pEm->mSpd_y = 0.0f;
            pEm->mJump_flag = 0;
        }
        if (com_damage_move(pEm)) {
            if (pEm->mRno3 == 0) {
                damage_quit(pEm, 0);
            } else {
                pEm->mDie_flag = 5;
                die_start(pEm, 1);
            }
        }
        break;
    }
}

#endif
