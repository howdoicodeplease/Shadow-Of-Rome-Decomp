// Recovered from em31.cpp: em31_special_terrace_run_up at 0x3a6510, 1396 bytes.
// em31 climb onto the terrace

// Recovered from em31.cpp: em31_special_terrace_run_up at 0x3a6510,
// 1396 bytes.
// em31 climbs onto the terrace. Already past z -900 it goes straight to the
// climb (state 10); otherwise it crouches (state 1), jumps over the wall to
// z -900 with a rise of 50 that gravity cancels half way through the jump
// motion (state 2), lands and stands up (state 3). State 10 turns towards
// the terrace and jumps at the motion's take-off mark, state 11 lands on the
// terrace floor and state 12 waits for the motion, points the neck and
// starts the landing motion.

#ifndef RECOVERED_EM31_SPECIAL_TERRACE_RUN_UP_CPP
#define RECOVERED_EM31_SPECIAL_TERRACE_RUN_UP_CPP

#include "include/vu0.h"

struct TERRACE {
    char pad0[2];
    unsigned char m2;
    char pad1[3];
    short m6;
};

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0xc - 9];
    unsigned char m12;
    unsigned char m13;
    char pad2[0x14 - 0xe];
    short m14;
    char pad3[0x20 - 0x16];
    TERRACE *m20;
    char pad4[0x45 - 0x24];
    unsigned char m45;
    char pad5[0x48 - 0x46];
    unsigned char m48;
};

class classADJ_SCR_MAN;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
    char pad0[0x34 - 4];
    int m34;
};

class classWEAPON {
public:
    char pad0[0xe0];
    char *me0;
};

class classEMNPC_CORE {
public:
    char pad0[2];
    unsigned char mId;
    char pad1[0x20 - 3];
    unsigned long long m20;
    char pad2[0x90 - 0x28];
    sceVu0FVECTOR mPos;
    sceVu0FVECTOR mOld_pos;
    char pad3[0xb2 - 0xb0];
    short mB2;
    char pad4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad5[0x240 - 0x220];
    float mSpd_x;                   // +0x240
    float mSpd_y;                   // +0x244
    float mSpd_z;                   // +0x248
    char pad5b[0x254 - 0x24c];
    float mAcc_y;                   // +0x254
    char pad5c[0x4c8 - 0x258];
    signed char mJump_flag;
    char pad6[0x4cd - 0x4c9];
    signed char mMuteki_flag;
    char pad7[0x730 - 0x4ce];
    signed char m730;
    char pad8[0x73b - 0x731];
    unsigned char m73b;
    char pad9[0x750 - 0x73c];
    short mNeck_adj_flag;           // +0x750
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern classADJ_SCR_MAN DAT_004c8a60;
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void Dir_move(short *, short, short);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int frame_no_max_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, float *, float *);
int Adj_scr_floor_height_check_main(classADJ_SCR_MAN *, float *, float *, float (*)[4], float (*)[4]);
extern "C" void motion_adj_neck_dir(classEMNPC_CORE *, int);

void em31_special_terrace_run_up(classEMNPC_CORE *pEm)
{
    sceVu0FVECTOR oldvec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;
    float dist;
    unsigned int frame;

    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f4c->m8 = 1;
        DAT_004b1f4c->m45 = 1;
        if (pEm->mPos[2] <= -900.0f) {
            pEm->m73b = 10;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2738, 64);
        } else {
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2747, 64);
            pEm->mSpd_z = 0.0f;
            pEm->mSpd_x = 0.0f;
        }
        break;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->m73b++;
            pEm->mJump_flag = 1;
            se_call_setid_com(0x242f0600, (unsigned int)pEm, 2, pEm->mId, pEm->mPos, 0, 0, 0);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2748, 0x40000);
            dist = -900.0f - pEm->mPos[2];
            frame = frame_no_max_get(pEm->mpMotion, 0);
            pEm->mSpd_x = 0.0f;
            pEm->mSpd_z = dist / frame;
            pEm->mSpd_y = 50.0f;
            pEm->mAcc_y = -(pEm->mSpd_y / (frame / 2));
        }
        break;
    case 2:
        pEm->mpMotion->m34 |= 8;
        pEm->mPos[0] += pEm->mSpd_x;
        pEm->mPos[1] += pEm->mSpd_y;
        pEm->mPos[2] += pEm->mSpd_z;
        pEm->mSpd_y += pEm->mAcc_y;
        pEm->m730 |= 1;
        Dir_move(&pEm->mB2, DAT_004b1f4c->m20->m6, 128);
        sceVu0CopyVector(oldvec, pEm->mPos);
        oldvec[1] = pEm->mOld_pos[1];
        if (pEm->mJump_flag &&
            Adj_scr_floor_height_check_main(&DAT_004c8a60, oldvec, pEm->mPos, &is_pos, &is_norm)) {
            pEm->m73b++;
            pEm->mJump_flag = 0;
            sceVu0CopyVector(pEm->mPos, is_pos);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2741, 0x40040);
        }
        break;
    case 3:
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->m73b = 10;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2738, 64);
        }
        break;
    case 10:
        pEm->mpMotion->m34 |= 8;
        Dir_move(&pEm->mB2, DAT_004b1f4c->m20->m6, 128);
        if (seq_get(pEm->mpMotion, 0) & 0x20000) {
            pEm->m73b++;
            pEm->m730 |= 7;
            pEm->mJump_flag = 1;
            pEm->mMuteki_flag = -1;
            se_call_setid_com(0x242f0600, (unsigned int)pEm, 2, pEm->mId, pEm->mPos, 0, 0, 0);
        }
        break;
    case 11:
        pEm->m730 |= 7;
        pEm->mpMotion->m34 |= 8;
        Dir_move(&pEm->mB2, DAT_004b1f4c->m20->m6, 128);
        if (pEm->mJump_flag && Adj_scr_floor_height_check(&DAT_004c8a60, pEm->mPos, is_pos, is_norm)) {
            float d = pEm->mPos[1] - is_pos[1];

            if ((d < 0.0f ? -d : d) < 5.0f) {
                pEm->m73b++;
                pEm->mJump_flag = 0;
                pEm->m730 &= ~2;
                sceVu0CopyVector(pEm->mPos, is_pos);
            }
        }
    case 12:
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->m73b++;
            pEm->mJump_flag = 0;
            pEm->mNeck_adj_flag = 3;
            motion_adj_neck_dir(pEm, -1);
            pEm->mpMotion->frame_set(2608, 64);
            DAT_004b1f4c->m8 = 0;
            DAT_004b1f4c->m13 = 0;
            DAT_004b1f4c->m12 = 0;
        }
        break;
    }
}

#endif
