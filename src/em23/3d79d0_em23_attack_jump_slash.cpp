// Recovered from em23.cpp: em23_attack_jump_slash at 0x3d79d0, 604 bytes.
// em23_attack_jump_slash

#ifndef RECOVERED_EM23_ATTACK_JUMP_SLASH_CPP
#define RECOVERED_EM23_ATTACK_JUMP_SLASH_CPP

// Recovered from em23.cpp: em23_attack_jump_slash at 0x3d79d0, 604 bytes.
// The em23 boss's jumping slash. The first frame starts the attack and its
// motion. From frame 20 it is airborne; at frame 58 it lands, with the hit
// effect and particles at its weapon's tip. Every frame it is kept on the
// floor below its last height, turns toward its target while the motion
// allows, and updates the attack; the attack ends with the motion.

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classCHARACTER;
class classEFFECT;
class classPLAYER;
class classWORK_MAN;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
    unsigned char _pad_4[0x34 - 4];
    unsigned int mAttr;            // +0x34
};

struct EM23_SHARE {
    unsigned char _pad_0[8];
    unsigned char m8;              // +0x08
    unsigned char _pad_9[0x14 - 9];
    short m14;                     // +0x14
    unsigned char _pad_16[0x24 - 0x16];
    unsigned char m24;             // +0x24
};

class classWEAPON {
public:
    unsigned char _pad_0[0xe0];
    float (*mpMtx)[4][4];          // +0xe0
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[8];
    unsigned long mCondition2;             // +0x030
    unsigned char _pad_38[0x90 - 0x38];
    sceVu0FVECTOR mPos;                    // +0x090
    sceVu0FVECTOR mOld;                    // +0x0a0
    unsigned char _pad_b0[2];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion_spline;  // +0x21c
    unsigned char _pad_220[0x4c8 - 0x220];
    signed char mJump_flag;                // +0x4c8
    unsigned char _pad_4c9[0x51c - 0x4c9];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x71d - 0x524];
    unsigned char mAttack_hit_flag;        // +0x71d
    unsigned char _pad_71e[0x73b - 0x71e];
    unsigned char mEmnpc_rno3;             // +0x73b
};

extern EM23_SHARE * DAT_004b1fe4 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern classADJ_SCR_MAN DAT_004c8a60;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" classEFFECT * Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);
extern "C" void Set_hit_particle(float *);
extern "C" int Adj_scr_floor_height_check_main(classADJ_SCR_MAN *, float *, float *, float *, float *);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" int Dir_move(short *, short, short);
extern "C" void com_attack_param_set(classCHARACTER *);

void em23_attack_jump_slash(classEMNPC_CORE * pEm)
{
    classPLAYER * pPl;
    sceVu0FVECTOR vec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->mEmnpc_rno3) {
    case 0:
        pEm->mEmnpc_rno3++;
        pEm->mAttack_hit_flag = 0;
        DAT_004b1fe4->m8 = 1;
        com_attack_param_init((classCHARACTER *)pEm, 1, 7);
        com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 189);
        pEm->mpMotion_spline->set(2637, 64);
        frame_add_set(pEm->mpMotion_spline, DAT_004b1fe4->m24 ? 384 : 256, 0);
        pEm->mpMotion_spline->mAttr |= 8;
        pEm->mCondition |= 0x80000000UL;
    case 1:
        if (frame_no_get(pEm->mpMotion_spline, 0) >= 20) {
            pEm->mJump_flag = 1;
        }
        if (frame_no_get(pEm->mpMotion_spline, 0) >= 58) {
            pEm->mEmnpc_rno3++;
            pEm->mJump_flag = 0;
            Set_tbl_efc_pos(5, 0, 0x8000, pEm->mpWeapon[0]->mpMtx[3][3]);
            Set_hit_particle(pEm->mpWeapon[0]->mpMtx[3][3]);
        }
    case 2:
        sceVu0CopyVector(vec, pEm->mPos);
        vec[1] = pEm->mOld[1];
        if (Adj_scr_floor_height_check_main(&DAT_004c8a60, vec, pEm->mPos, is_pos, is_norm)) {
            pEm->mJump_flag = 0;
            sceVu0CopyVector(pEm->mPos, is_pos);
        }
        if (seq_get(pEm->mpMotion_spline, 0) & 0x800000) {
            Dir_move(&pEm->mDir_y, DAT_004b1fe4->m14, 48);
        }
        com_attack_param_set((classCHARACTER *)pEm);
        if (pEm->mpMotion_spline->end_check(0)) {
            DAT_004b1fe4->m8 = 0;
            pEm->mJump_flag = 0;
            pEm->mpMotion_spline->mAttr &= ~8;
        }
        pEm->mCondition |= 0x40000000;
        break;
    }
    pEm->mCondition2 |= 0x1000000000000UL;
}

#endif
