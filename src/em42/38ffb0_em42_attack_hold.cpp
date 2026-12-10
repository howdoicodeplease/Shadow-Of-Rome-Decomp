// Recovered from em42.cpp: em42_attack_hold at 0x38ffb0, 1580 bytes.
// em42_attack_hold

#ifndef RECOVERED_EM42_ATTACK_HOLD_CPP
#define RECOVERED_EM42_ATTACK_HOLD_CPP

// em42_attack_hold at 0x38ffb0, 1580 bytes.

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classCHARACTER;
class classHIT_MAN;
class classWORK_MAN;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

struct EM42_SHARE {
    unsigned char _pad_0[4];
    short m4;                      // +0x04
    unsigned char _pad_6[2];
    unsigned char m8;              // +0x08
    unsigned char m9;              // +0x09
    short ma;                      // +0x0a
    unsigned char _pad_c[0x14 - 0xc];
    short m14;                     // +0x14
};

class classPLAYER {
public:
    unsigned char _pad_0[0x430];
    unsigned char mHit[0x4cd - 0x430]; // +0x430
    signed char mMuteki_flag;      // +0x4cd
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;                  // +0x001
    unsigned char mId;                     // +0x002
    unsigned char _pad_3[0x90 - 3];
    sceVu0FVECTOR mPos;                    // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpMtx)[4][4];                  // +0x0e0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE * mpMotion_spline;  // +0x21c
    unsigned char _pad_220[0x4cd - 0x220];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x71d - 0x4ce];
    unsigned char mAttack_hit_flag;        // +0x71d
    unsigned char _pad_71e[0x738 - 0x71e];
    unsigned char mEmnpc_rno0;             // +0x738
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char mEmnpc_rno2;             // +0x73a
    unsigned char mEmnpc_rno3;             // +0x73b
};

extern EM42_SHARE * DAT_004b1f0c __attribute__((section(".sdata")));
extern classHIT_MAN DAT_004b1c08 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern "C" unsigned int DAT_004be564;
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void Vu0_make_matrix_Y(void *, short);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, int, float *, float *, float *, int);
extern "C" void em42_attack_trunk(classEMNPC_CORE *);
extern "C" void com_attack_param_init(classEMNPC_CORE *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_CORE *, int, int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" int Dir_move(short *, short, short);
extern "C" void com_attack_param_set(classEMNPC_CORE *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" int aux_control_start(classPLAYER *, classEMNPC_CORE *, void *, unsigned int, int);
extern "C" void hit_remove(classHIT_MAN *, void *);
extern "C" void se_call_setid_com(unsigned int, void *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void seq_on(classMOTION_SPLINE *, unsigned int, unsigned int);
extern "C" int em42_attack_hold_pl_control(classPLAYER *);

void em42_attack_hold(classEMNPC_CORE * pEm)
{
    classPLAYER * pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    sceVu0FVECTOR ofs = {0.0f, 100.0f, 1000.0f, 0.0f};
    sceVu0FVECTOR vec;
    sceVu0FMATRIX mat;

    switch (pEm->mEmnpc_rno3) {
    case 0:
        Vu0_make_matrix_Y(mat, pEm->mDir_y);
        sceVu0ApplyMatrix(vec, mat, ofs);
        sceVu0AddVector(vec, pEm->mPos, vec);
        if (Adj_scr_line_check(&DAT_004c8a60, 1, vec, pEm->mPos, 0, 0) & 1) {
            DAT_004b1f0c->m9 = (RAND_STEP() & 1) ? 35 : 34;
            if (DAT_004b1f0c->m9 == 34)
                *(unsigned int *)&pEm->mEmnpc_rno0 = 0x201;
            if (DAT_004b1f0c->m9 == 35)
                *(unsigned int *)&pEm->mEmnpc_rno0 = 0x10201;
            em42_attack_trunk(pEm);
            break;
        }
        pEm->mEmnpc_rno3++;
        pEm->mAttack_hit_flag = 0;
        DAT_004b1f0c->m8 = 1;
        DAT_004b1f0c->ma = 0;
        com_attack_param_init(pEm, 0, 6);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion_spline->set(2581, 64);
        break;
    case 1:
        if (seq_get(pEm->mpMotion_spline, 0) & 0x800000)
            Dir_move(&pEm->mDir_y, DAT_004b1f0c->m14, 2);
        com_attack_param_set(pEm);
        if ((seq_get(pEm->mpMotion_spline, 0) & 0x20000) && !(pEm->mAttack_hit_flag & 0x10)) {
            pEm->mEmnpc_rno3 = 10;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion_spline->set((frame_no_get(pEm->mpMotion_spline, 0) << 16) | 0xa1e, 64);
        } else if (pEm->mAttack_hit_flag & 1) {
            if (!(DAT_004be564 & 0x800)) {
                if (aux_control_start(pPl, pEm, (void *)em42_attack_hold_pl_control, 0, -1) >= 0) {
                    pEm->mEmnpc_rno3++;
                    pEm->mMuteki_flag = -1;
                    pPl->mMuteki_flag = -1;
                    hit_remove(&DAT_004b1c08, pPl->mHit);
                    se_call_setid_com(0x3842090a, pEm, pEm->mGroup, pEm->mId, pEm->mpMtx[28][3], 0, 0, 0);
                    com_attack_param_init(pEm, 0, 10);
                } else {
                    pEm->mAttack_hit_flag &= ~0x10;
                }
            } else {
                pEm->mAttack_hit_flag &= ~0x10;
            }
        }
        break;
    case 2:
        if (frame_no_get(pEm->mpMotion_spline, 0) < 81)
            seq_on(pEm->mpMotion_spline, 0x80000000, 0);
        com_attack_param_set(pEm);
        if (pEm->mpMotion_spline->end_check(0)) {
            pEm->mEmnpc_rno3++;
            DAT_004b1f0c->m4 = 300;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion_spline->set(2582, 64);
        }
        break;
    case 3:
        if (seq_get(pEm->mpMotion_spline, 0) & 0x40000)
            se_call_setid_com(0x4142090a, pEm, pEm->mGroup, pEm->mId, pEm->mpMtx[32][3], 0, 0, 0);
        if (DAT_004b1f0c->m4 != 0)
            DAT_004b1f0c->m4--;
        if (DAT_004b1f0c->ma == 1 || DAT_004b1f0c->m4 == 0) {
            pEm->mEmnpc_rno3 = 7;
            pEm->mMuteki_flag = 0;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion_spline->set(2584, 64);
        } else if (DAT_004b1f0c->ma == -1) {
            pEm->mEmnpc_rno3++;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion_spline->set(2583, 64);
            com_attack_param_init(pEm, 0, 11);
        }
        break;
    case 4:
        if (frame_no_get(pEm->mpMotion_spline, 0) >= 30 && frame_no_get(pEm->mpMotion_spline, 0) < 81) {
            seq_on(pEm->mpMotion_spline, 0x80000000, 0);
            com_attack_param_set(pEm);
        }
        if (frame_no_get(pEm->mpMotion_spline, 0) == 80)
            se_call_setid_com(0x4042090a, pEm, pEm->mGroup, pEm->mId, pEm->mpMtx[32][3], 0, 0, 0);
        if (pEm->mpMotion_spline->end_check(0)) {
            pEm->mMuteki_flag = 0;
            DAT_004b1f0c->m8 = 0;
        }
        break;
    case 7:
        if (pEm->mpMotion_spline->end_check(0))
            DAT_004b1f0c->m8 = 0;
        break;
    case 10:
        if (pEm->mpMotion_spline->end_check(0))
            DAT_004b1f0c->m8 = 0;
        break;
    }
}

#endif
