// Recovered from em31.cpp: em31_attack_hedge_go_round at 0x3a8fa0, 1276 bytes.
// em31 hedge jump attack

// Recovered from em31.cpp: em31_attack_hedge_go_round at 0x3a8fa0,
// 1276 bytes.
// em31 jumps over the hedge to attack from the other side. State 0 picks
// the nearer of route nodes 2 and 6, and the side to go round (1024 or
// 3072) from its current heading, then crouches. State 1 jumps towards the
// node with a rise of 50 that gravity cancels half way through the jump;
// state 2 flies and lands on the floor; state 3 starts the attack (motion
// 2628) and state 4 aims it until the motion ends.

#ifndef RECOVERED_EM31_ATTACK_HEDGE_GO_ROUND_CPP
#define RECOVERED_EM31_ATTACK_HEDGE_GO_ROUND_CPP

#include "include/vu0.h"

struct EMPLOT_EMR_NODE_WORK {
    char pad0[0x20];
    float mPos[4];                  // +0x20
};

class classENEMY_PLOT;
struct EMPLOT_EMR_COURSE_WORK;
class classWORK_MAN;
class classPLAYER;

struct MOTION_DATA {
    char pad0[0xb0];
    unsigned short mFrame_max;      // +0xb0
};

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0xc - 9];
    unsigned char m12;
    unsigned char m13;
    char pad2[0x14 - 0xe];
    short mAtk_dir;                 // +0x14
    char pad3[0x24 - 0x16];
    EMPLOT_EMR_COURSE_WORK *mpCourse; // +0x24
    EMPLOT_EMR_NODE_WORK *mpNode;   // +0x28
    char pad3b[0x2e - 0x2c];
    short mRound_dir;               // +0x2e
    char pad4[0x45 - 0x30];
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
    char pad4[0x210 - 0xb4];
    MOTION_DATA *mpMotion_data;     // +0x210
    char pad4b[0x21c - 0x214];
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
    char pad7[0x71d - 0x4ce];
    unsigned char mAttack_hit_flag; // +0x71d
    char pad7b[0x730 - 0x71e];
    signed char m730;
    char pad8[0x73b - 0x731];
    unsigned char m73b;
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern classENEMY_PLOT DAT_00556a10;
extern classADJ_SCR_MAN DAT_004c8a60;
extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" EMPLOT_EMR_NODE_WORK *node_work_get_id(classENEMY_PLOT *, EMPLOT_EMR_COURSE_WORK *, int);
extern "C" float Vu0_distance(float *, float *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int frame_no_max_get(classMOTION_SPLINE *, unsigned int);
extern "C" void Dir_move(short *, short, short);
int Adj_scr_floor_height_check_main(classADJ_SCR_MAN *, float *, float *, float (*)[4], float (*)[4]);
extern "C" void com_attack_param_init(classEMNPC_CORE *, int, int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_attack_param_set(classEMNPC_CORE *);

#define ABS(x) ((x) < 0 ? -(x) : (x))

void em31_attack_hedge_go_round(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl;
    EMPLOT_EMR_NODE_WORK *pEnw0;
    EMPLOT_EMR_NODE_WORK *pEnw1;
    sceVu0FVECTOR oldvec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;
    float dist0;
    float dist1;
    unsigned int frame;
    short dir;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        pEm->mAttack_hit_flag = 0;
        DAT_004b1f4c->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_set(2747, 64);
        pEnw0 = node_work_get_id(&DAT_00556a10, DAT_004b1f4c->mpCourse, 2);
        dist0 = Vu0_distance(pEm->mPos, pEnw0->mPos);
        pEnw1 = node_work_get_id(&DAT_00556a10, DAT_004b1f4c->mpCourse, 6);
        dist1 = Vu0_distance(pEm->mPos, pEnw1->mPos);
        if (dist0 < dist1) {
            dir = 3072 - pEm->mB2;
            DAT_004b1f4c->mRound_dir = (ABS(dir) < 1024) ? 3072 : 1024;
            DAT_004b1f4c->mpNode = pEnw0;
        } else {
            dir = 1024 - pEm->mB2;
            DAT_004b1f4c->mRound_dir = (ABS(dir) < 1024) ? 1024 : 3072;
            DAT_004b1f4c->mpNode = pEnw1;
        }
        break;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->m73b++;
            pEm->mJump_flag = 1;
            se_call_setid_com(0x242f0600, (unsigned int)pEm, 2, pEm->mId, pEm->mPos, 0, 0, 0);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2748, 0x40000);
            frame = frame_no_max_get(pEm->mpMotion, 0);
            pEm->mSpd_x = (DAT_004b1f4c->mpNode->mPos[0] - pEm->mPos[0]) / frame;
            pEm->mSpd_y = 50.0f;
            pEm->mAcc_y = -(pEm->mSpd_y / ((unsigned int)pEm->mpMotion_data->mFrame_max / 2));
        }
        break;
    case 2:
        pEm->mpMotion->m34 |= 8;
        Dir_move(&pEm->mB2, DAT_004b1f4c->mRound_dir, 64);
        pEm->mPos[0] += pEm->mSpd_x;
        pEm->mPos[1] += pEm->mSpd_y;
        pEm->mSpd_y += pEm->mAcc_y;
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
            pEm->m73b++;
            com_attack_param_init(pEm, 1, 14);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2628, 64);
            pEm->m20 |= 0x80000000UL;
        }
        break;
    case 4:
        if (seq_get(pEm->mpMotion, 0) & 0x800000) {
            Dir_move(&pEm->mB2, DAT_004b1f4c->mAtk_dir, 64);
        }
        com_attack_param_set(pEm);
        if (pEm->mpMotion->v1(0) != 0) {
            DAT_004b1f4c->m8 = 0;
            DAT_004b1f4c->m13 = 0;
            DAT_004b1f4c->m12 = 0;
        }
        pEm->m20 |= 0x40000000;
        break;
    }
}

#endif
