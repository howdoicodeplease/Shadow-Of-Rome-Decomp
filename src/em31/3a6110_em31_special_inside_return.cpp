// Recovered from em31.cpp: em31_special_inside_return at 0x3a6110, 1024 bytes.
// em31 jump back into the arena

// Recovered from em31.cpp: em31_special_inside_return at 0x3a6110,
// 1024 bytes.
// em31 jumps back over the wall into the arena. State 0 picks the enemy
// route node nearest to it (route 1 for enemy 49, otherwise route 2) and
// starts the crouch motion. State 10 jumps when the crouch ends, with a
// horizontal speed that reaches the node in the jump motion's length and a
// rise of 50 that gravity cancels at half way. State 11 flies towards the
// node and lands on the floor; state 12 waits for the landing motion and
// clears the shared terrace state.

#ifndef RECOVERED_EM31_SPECIAL_INSIDE_RETURN_CPP
#define RECOVERED_EM31_SPECIAL_INSIDE_RETURN_CPP

#include "include/vu0.h"

struct EMPLOT_EMR_NODE_WORK {
    char pad0[0x20];
    float mPos[4];                  // +0x20
};

class classENEMY_PLOT;

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0xc - 9];
    unsigned char m12;
    unsigned char m13;
    unsigned char m0e;
    char pad2[0x28 - 0xf];
    EMPLOT_EMR_NODE_WORK *mpNode;
    char pad4[0x45 - 0x2c];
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
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern classENEMY_PLOT DAT_00556a10;
extern classADJ_SCR_MAN DAT_004c8a60;
extern "C" EMPLOT_EMR_NODE_WORK *emr_near_node_get(classENEMY_PLOT *, float *, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int frame_no_max_get(classMOTION_SPLINE *, unsigned int);
short Dir_get(float x0, float z0, float x1, float z1);
extern "C" void Dir_move(short *, short, short);
int Adj_scr_floor_height_check_main(classADJ_SCR_MAN *, float *, float *, float (*)[4], float (*)[4]);

void em31_special_inside_return(classEMNPC_CORE *pEm)
{
    sceVu0FVECTOR tgtvec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;
    short dir;
    unsigned int frame;

    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f4c->m8 = 1;
        DAT_004b1f4c->mpNode = emr_near_node_get(&DAT_00556a10, pEm->mPos, 0);
        pEm->m73b = 10;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_set(2747, 64);
        DAT_004b1f4c->mpNode = emr_near_node_get(&DAT_00556a10, pEm->mPos, pEm->mId == 49 ? 1 : 2);
        pEm->mSpd_z = 0.0f;
        pEm->mSpd_x = 0.0f;
        break;
    case 1:
        break;
    case 10:
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->m73b++;
            pEm->mJump_flag = 1;
            se_call_setid_com(0x242f0600, (unsigned int)pEm, 2, pEm->mId, pEm->mPos, 0, 0, 0);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2748, 0x40000);
            frame = frame_no_max_get(pEm->mpMotion, 0);
            pEm->mSpd_x = (DAT_004b1f4c->mpNode->mPos[0] - pEm->mPos[0]) / frame;
            pEm->mSpd_z = (DAT_004b1f4c->mpNode->mPos[2] - pEm->mPos[2]) / frame;
            pEm->mSpd_y = 50.0f;
            pEm->mAcc_y = -(pEm->mSpd_y / (frame / 2));
        }
        break;
    case 11:
        pEm->mpMotion->m34 |= 8;
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], DAT_004b1f4c->mpNode->mPos[0],
                      DAT_004b1f4c->mpNode->mPos[2]);
        Dir_move(&pEm->mB2, dir, 128);
        pEm->mPos[0] += pEm->mSpd_x;
        pEm->mPos[1] += pEm->mSpd_y;
        pEm->mPos[2] += pEm->mSpd_z;
        pEm->mSpd_y += pEm->mAcc_y;
        sceVu0CopyVector(tgtvec, pEm->mPos);
        tgtvec[1] = pEm->mOld_pos[1];
        if (pEm->mJump_flag &&
            Adj_scr_floor_height_check_main(&DAT_004c8a60, tgtvec, pEm->mPos, &is_pos, &is_norm)) {
            pEm->m73b++;
            pEm->mJump_flag = 0;
            sceVu0CopyVector(pEm->mPos, is_pos);
            pEm->mpMotion->m34 &= ~8;
            pEm->mSpd_x = pEm->mSpd_y = pEm->mSpd_z = 0.0f;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2741, 0x40000);
        }
        break;
    case 12:
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->m73b++;
            DAT_004b1f4c->m8 = 0;
            DAT_004b1f4c->m13 = 0;
            DAT_004b1f4c->m12 = 0;
            DAT_004b1f4c->m0e = 0;
        }
        break;
    }
}

#endif
