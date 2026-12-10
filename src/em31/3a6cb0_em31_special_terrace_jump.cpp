// Recovered from em31.cpp: em31_special_terrace_jump at 0x3a6cb0, 976 bytes.
// em31 jump up onto the terrace

// Recovered from em31.cpp: em31_special_terrace_jump at 0x3a6cb0, 976 bytes.
// A jump up onto the terrace. State 0 starts the run-up motion (2754).
// State 1 turns towards the terrace; when the motion reaches its take-off
// mark (sequence bit 0x20000) it shouts, becomes invulnerable and jumps,
// with a speed along the terrace's axis (x for type 0, z for type 2) that
// covers the distance to the terrace point by 16 frames before the motion
// ends. State 2 moves and lands on the floor once within 5 of it; state 3
// waits for the motion, points the neck and starts the landing motion.

#ifndef RECOVERED_EM31_SPECIAL_TERRACE_JUMP_CPP
#define RECOVERED_EM31_SPECIAL_TERRACE_JUMP_CPP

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
    char pad5b[0x4c8 - 0x24c];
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
extern "C" void motion_adj_neck_dir(classEMNPC_CORE *, int);

void em31_special_terrace_jump(classEMNPC_CORE *pEm)
{
    static float terrace_point_tbl[5][2] = {
        { 0.0f, 0.0f }, { 0.0f, 980.0f }, { 0.0f, -1050.0f }, { 2.0f, -1200.0f }, { 2.0f, -1200.0f },
    };
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;
    float *pTp;
    float dist;
    unsigned int frame;

    pTp = terrace_point_tbl[DAT_004b1f4c->m20->m2];
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f4c->m8 = 1;
        DAT_004b1f4c->m45 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_set(2754, 64);
    case 1:
        pEm->mpMotion->m34 |= 8;
        Dir_move(&pEm->mB2, DAT_004b1f4c->m20->m6, 128);
        if (seq_get(pEm->mpMotion, 0) & 0x20000) {
            pEm->m73b++;
            pEm->m730 |= 7;
            pEm->mMuteki_flag = -1;
            pEm->mJump_flag = 1;
            se_call_setid_com(0x242f0600, (unsigned int)pEm, 2, pEm->mId, pEm->mPos, 0, 0, 0);
            switch ((int)pTp[0]) {
            case 0:
                dist = pTp[1] - pEm->mPos[0];
                frame = frame_no_max_get(pEm->mpMotion, 0) - 16;
                frame -= frame_no_get(pEm->mpMotion, 0);
                pEm->mSpd_x = dist / frame;
                pEm->mSpd_z = 0.0f;
                break;
            case 2:
                dist = pTp[1] - pEm->mPos[2];
                frame = frame_no_max_get(pEm->mpMotion, 0) - 16;
                frame -= frame_no_get(pEm->mpMotion, 0);
                pEm->mSpd_x = 0.0f;
                pEm->mSpd_z = dist / frame;
                break;
            }
        }
        break;
    case 2:
        pEm->m730 |= 7;
        pEm->mpMotion->m34 |= 8;
        pEm->mPos[0] += pEm->mSpd_x;
        pEm->mPos[2] += pEm->mSpd_z;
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
    case 3:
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
