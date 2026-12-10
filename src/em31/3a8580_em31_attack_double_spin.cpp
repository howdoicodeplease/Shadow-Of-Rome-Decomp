// Recovered from em31.cpp: em31_attack_double_spin at 0x3a8580, 2256 bytes.
// em31 double spin attack

// Recovered from em31.cpp: em31_attack_double_spin at 0x3a8580,
// 2256 bytes.
// The two em31s jump to either side of their target and spin through it
// together. State 0 takes the midpoint between the partners; state 1 winds
// up (with a shout at frame 20); state 2 jumps to a point offset from the
// midpoint, turned to its side; state 3 flies and lands facing across.
// State 4 starts the spin only if the partner is in the same step and on
// the same level, heading at speed 2 for the target; state 5 starts the
// attack and state 6 spins for 120 frames with a whoosh every 15.

#ifndef RECOVERED_EM31_ATTACK_DOUBLE_SPIN_CPP
#define RECOVERED_EM31_ATTACK_DOUBLE_SPIN_CPP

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

class classEMNPC_CORE;

struct GAME_STATE {
    char pad0[4];
    short mStream_timer;            // +0x4
    char pad0b[8 - 6];
    unsigned char m8;
    char pad1[0xc - 9];
    unsigned char m12;
    unsigned char m13;
    char pad2[0x14 - 0xe];
    short mAtk_dir;                 // +0x14
    char pad3[0x1c - 0x16];
    classEMNPC_CORE *mpPartner;     // +0x1c
    char pad3a[0x24 - 0x20];
    EMPLOT_EMR_COURSE_WORK *mpCourse; // +0x24
    EMPLOT_EMR_NODE_WORK *mpNode;   // +0x28
    short mStream_spd;              // +0x2c
    short mRound_dir;               // +0x2e
    sceVu0FVECTOR mTgt_pos;         // +0x30
    char pad4[0x45 - 0x40];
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

struct EM31_PARTS {
    char pad0[0x2b0];
    sceVu0FVECTOR mMouth_pos;       // +0x2b0
};

class classEMNPC_CORE {
public:
    char pad0[2];
    unsigned char mId;
    char pad1[0x15 - 3];
    unsigned char mRno1;            // +0x15
    char pad1b[0x20 - 0x16];
    unsigned long long m20;
    char pad2[0x90 - 0x28];
    sceVu0FVECTOR mPos;
    sceVu0FVECTOR mOld_pos;
    char pad3[0xb2 - 0xb0];
    short mB2;
    char pad4a[0xe0 - 0xb4];
    EM31_PARTS *mpParts;            // +0xe0
    char pad4[0x210 - 0xe4];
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
    char pad6b[0x514 - 0x4ce];
    classEMNPC_CORE *mpTarget;      // +0x514
    char pad6c[0x51c - 0x518];
    classEMNPC_CORE *mpWeapon;      // +0x51c
    char pad6d[0x651 - 0x520];
    signed char mAtk_spin_flag;     // +0x651
    char pad7[0x71d - 0x652];
    unsigned char mAttack_hit_flag; // +0x71d
    char pad7b[0x730 - 0x71e];
    signed char m730;
    char pad8[0x738 - 0x731];
    unsigned char mEmnpc_rno0;      // +0x738
    unsigned char mEmnpc_rno1;      // +0x739
    char pad8b[0x73b - 0x73a];
    unsigned char m73b;
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
short Dir_get(float x0, float z0, float x1, float z1);
void Vu0_make_matrix_Y(float (*m)[4], short ry);
extern "C" void Dir_move(short *, short, short);
int Adj_scr_floor_height_check_main(classADJ_SCR_MAN *, float *, float *, float (*)[4], float (*)[4]);
extern "C" void com_attack_param_init(classEMNPC_CORE *, int, int);
extern "C" void com_attack_param_set(classEMNPC_CORE *);

void em31_attack_double_spin(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    sceVu0FVECTOR centervec;
    sceVu0FVECTOR tgtvec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;
    sceVu0FVECTOR ofsvec = { 113.12f, 0.0f, 10.87f, 0.0f };
    sceVu0FMATRIX mat;
    short dir;

    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        pEm->mAttack_hit_flag = 0;
        DAT_004b1f4c->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_set(2744, 64);
        sceVu0AddVector(centervec, pEm->mPos, DAT_004b1f4c->mpPartner->mPos);
        sceVu0DivVector(centervec, centervec, 2.0f);
        sceVu0CopyVector(DAT_004b1f4c->mTgt_pos, centervec);
        break;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) == 20) {
            se_call_setid_com(0x2d31090b, (unsigned int)pEm, 2, pEm->mId, pEm->mpParts->mMouth_pos, 0, 0, 0);
        }
        if (frame_no_get(pEm->mpMotion, 0) == 40) {
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(0x460ab8, 64);
        }
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->m73b++;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2747, 64);
        }
        break;
    case 2:
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->m73b++;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2748, 0x40000);
            sceVu0CopyVector(centervec, DAT_004b1f4c->mTgt_pos);
            dir = Dir_get(centervec[0], centervec[2], pEm->mPos[0], pEm->mPos[2]);
            Vu0_make_matrix_Y(mat, dir);
            sceVu0ApplyMatrix(ofsvec, mat, ofsvec);
            sceVu0AddVector(tgtvec, ofsvec, centervec);
            sceVu0SubVector(ofsvec, tgtvec, pEm->mPos);
            pEm->mSpd_x = ofsvec[0] / (unsigned int)pEm->mpMotion_data->mFrame_max;
            pEm->mSpd_z = ofsvec[2] / (unsigned int)pEm->mpMotion_data->mFrame_max;
            pEm->mSpd_y = 50.0f;
            pEm->mAcc_y = -(pEm->mSpd_y / ((unsigned int)pEm->mpMotion_data->mFrame_max / 2));
            pEm->m730 |= 1;
            pEm->mJump_flag = 1;
            se_call_setid_com(0x242f0600, (unsigned int)pEm, 2, pEm->mId, pEm->mPos, 0, 0, 0);
            pEm->mpMotion->m34 |= 8;
        }
        break;
    case 3:
        pEm->m730 |= 1;
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], DAT_004b1f4c->mpPartner->mPos[0],
                      DAT_004b1f4c->mpPartner->mPos[2]);
        Dir_move(&pEm->mB2, (dir + 1024) & 0xfff, 128);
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
    case 4:
        if (pEm->mpMotion->v1(0) != 0) {
            float d;

            if (DAT_004b1f4c->mpPartner->mRno1 != 1) {
                DAT_004b1f4c->m8 = 0;
                DAT_004b1f4c->m13 = 0;
                DAT_004b1f4c->m12 = 0;
                break;
            }
            if (DAT_004b1f4c->mpPartner->mEmnpc_rno0 != 1 || DAT_004b1f4c->mpPartner->mEmnpc_rno1 != 8) {
                DAT_004b1f4c->m8 = 0;
                DAT_004b1f4c->m13 = 0;
                DAT_004b1f4c->m12 = 0;
                break;
            }
            d = pEm->mPos[1] - DAT_004b1f4c->mpPartner->mPos[1];
            if ((d < 0.0f ? -d : d) > 10.0f) {
                DAT_004b1f4c->m8 = 0;
                DAT_004b1f4c->m13 = 0;
                DAT_004b1f4c->m12 = 0;
                break;
            }
            pEm->m73b++;
            sceVu0AddVector(centervec, pEm->mPos, DAT_004b1f4c->mpPartner->mPos);
            sceVu0DivVector(centervec, centervec, 2.0f);
            dir = Dir_get(centervec[0], centervec[2], pEm->mpTarget->mPos[0], pEm->mpTarget->mPos[2]);
            Vu0_make_matrix_Y(mat, dir);
            tgtvec[0] = 0.0f;
            tgtvec[1] = 0.0f;
            tgtvec[2] = 2.0f;
            tgtvec[3] = 0.0f;
            sceVu0ApplyMatrix(tgtvec, mat, tgtvec);
            pEm->mSpd_x = tgtvec[0];
            pEm->mSpd_z = tgtvec[2];
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2619, 64);
            pEm->m20 |= 0x80000000UL;
        }
        break;
    case 5:
        pEm->m730 |= 1;
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->m73b++;
            DAT_004b1f4c->mStream_timer = 120;
            com_attack_param_init(pEm, 1, 15);
            pEm->mAtk_spin_flag = 1;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_set(2620, 64);
        }
        pEm->m20 |= 0x40000000;
        break;
    case 6:
        if (DAT_004b1f4c->mStream_timer) {
            DAT_004b1f4c->mStream_timer--;
            if (DAT_004b1f4c->mStream_timer % 15 == 0) {
                se_call_setid_com(0x2ad00600, (unsigned int)pEm->mpWeapon, 4, pEm->mpWeapon->mId,
                                  pEm->mpWeapon->mPos, 0, 0, 0);
            }
        }
        pEm->mPos[0] += pEm->mSpd_x;
        pEm->mPos[2] += pEm->mSpd_z;
        pEm->m730 |= 1;
        com_attack_param_set(pEm);
        if (DAT_004b1f4c->mStream_timer == 0) {
            if (pEm->mpMotion->v1(0) != 0) {
                pEm->m73b++;
                com_wep_ex_motion_set(pEm, 0, 0);
                pEm->mpMotion->frame_set(2624, 64);
            }
        }
        pEm->m20 |= 0x40000000;
        break;
    case 7:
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
