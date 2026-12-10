// Recovered from em23.cpp: em23_attack_bows_return at 0x3d6ed0, 1232 bytes.
// em23_attack_bows_return

#ifndef RECOVERED_EM23_ATTACK_BOWS_RETURN_CPP
#define RECOVERED_EM23_ATTACK_BOWS_RETURN_CPP

// em23_attack_bows_return at 0x3d6ed0, 1232 bytes.

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classCHARACTER;
class classEFFECT;
class classENEMY_PLOT;
class classWORK_MAN;
struct EMPLOT_INDICATE_AREA_WORK;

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
    unsigned char _pad_16[0x2d - 0x16];
    unsigned char m2d;             // +0x2d
    unsigned char m2e;             // +0x2e
};

class classWEAPON {
public:
    unsigned char _pad_0[0xe0];
    float (*mpMtx)[4][4];          // +0xe0
};

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xe0 - 0xa0];
    float (*mpMtx)[4][4];          // +0xe0
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;                  // +0x001
    unsigned char mId;                     // +0x002
    unsigned char _pad_3[0x20 - 3];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[8];
    unsigned long mCondition2;             // +0x030
    unsigned char _pad_38[0x90 - 0x38];
    sceVu0FVECTOR mPos;                    // +0x090
    sceVu0FVECTOR mOld;                    // +0x0a0
    unsigned char _pad_b0[2];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpMtx)[4][4];                  // +0x0e0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE * mpMotion_spline;  // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    float mSpd[3];                         // +0x240
    unsigned char _pad_24c[4];
    float mAcc[3];                         // +0x250
    unsigned char _pad_25c[0x4c8 - 0x25c];
    signed char mJump_flag;                // +0x4c8
    unsigned char m4c9[4];
    unsigned char m4cd;                    // +0x4cd
    unsigned char _pad_4ce[0x51c - 0x4ce];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x71d - 0x524];
    unsigned char mAttack_hit_flag;        // +0x71d
    unsigned char _pad_71e[0x730 - 0x71e];
    signed char m730;                      // +0x730
    unsigned char _pad_731[0x73b - 0x731];
    unsigned char mEmnpc_rno3;             // +0x73b
};

extern EM23_SHARE * DAT_004b1fe4 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern classENEMY_PLOT DAT_00556a10;
extern classADJ_SCR_MAN DAT_004c8a60;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void se_call_setid_com(unsigned int, void *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" int Dir_move(short *, short, short);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" short Dir_get(float, float, float, float);
extern "C" void Vu0_make_matrix_Y(void *, short);
extern "C" EMPLOT_INDICATE_AREA_WORK * indicate_area_check(classENEMY_PLOT *, float *, int, int);
extern "C" float weapon_throw_spd_calc2(classEMNPC_CORE *, float *, float *, float, float, float, float, float, float *, int *);
extern "C" int Adj_scr_floor_height_check_main(classADJ_SCR_MAN *, float *, float *, float *, float *);
extern "C" classEFFECT * Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);
extern "C" void Set_hit_particle(float *);
extern "C" void com_attack_param_set(classCHARACTER *);
extern "C" float sqrtf(float);

void em23_attack_bows_return(classEMNPC_CORE * pEm)
{
    classPLAYER * pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    sceVu0FVECTOR tgt_pos = {0.0f, 0.0f, 200.0f, 0.0f};
    sceVu0FVECTOR vec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;
    sceVu0FMATRIX mat;
    short dir;
    int i;

    switch (pEm->mEmnpc_rno3) {
    case 0:
        pEm->mEmnpc_rno3++;
        pEm->mAttack_hit_flag = 0;
        DAT_004b1fe4->m2d = 1;
        DAT_004b1fe4->m2e = 0;
        DAT_004b1fe4->m8 = 1;
        com_attack_param_init((classCHARACTER *)pEm, 1, 7);
        com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 189);
        pEm->mpMotion_spline->set(2637, 0);
        pEm->mpMotion_spline->mAttr |= 8;
        pEm->mCondition |= 0x80000000UL;
        se_call_setid_com(0x29230900, pEm, pEm->mGroup, pEm->mId, pEm->mpMtx[10][3], 0, 0, 0);
    case 1:
        Dir_move(&pEm->mDir_y, DAT_004b1fe4->m14, 48);
        if (frame_no_get(pEm->mpMotion_spline, 0) >= 20) {
            pEm->mEmnpc_rno3++;
            pEm->mJump_flag = 1;
            dir = Dir_get(pPl->mPos[0], pPl->mPos[2], pEm->mPos[0], pEm->mPos[2]);
            for (i = 0; i < 4; i++) {
                Vu0_make_matrix_Y(mat, dir);
                sceVu0ApplyMatrix(vec, mat, tgt_pos);
                sceVu0AddVector(vec, vec, pPl->mpMtx[0][3]);
                if (indicate_area_check(&DAT_00556a10, vec, 0, 0)) break;
                dir = (dir + 1024) & 0xfff;
            }
            pEm->mSpd[0] = (vec[0] - pEm->mPos[0]) / 37.0f;
            pEm->mSpd[2] = (vec[2] - pEm->mPos[2]) / 37.0f;
            pEm->mSpd[1] = weapon_throw_spd_calc2(pEm, pEm->mPos, vec,
                sqrtf(pEm->mSpd[0] * pEm->mSpd[0] + pEm->mSpd[2] * pEm->mSpd[2]),
                0.8f, 0.0f, 0.0f, 3.4028235e38f, 0, 0);
            pEm->mAcc[0] = 0.0f;
            pEm->mAcc[1] = -0.8f;
            pEm->mAcc[2] = 0.0f;
        }
        break;
    case 2:
        if (indicate_area_check(&DAT_00556a10, pEm->mPos, 0, 0)) {
            pEm->mEmnpc_rno3++;
            pEm->m4cd = 0;
        }
        pEm->m730 |= 3;
    case 3:
        if (pEm->mJump_flag) {
            pEm->mPos[0] += pEm->mSpd[0];
            pEm->mPos[1] += pEm->mSpd[1];
            pEm->mPos[2] += pEm->mSpd[2];
            pEm->mSpd[0] += pEm->mAcc[0];
            pEm->mSpd[1] += pEm->mAcc[1];
            pEm->mSpd[2] += pEm->mAcc[2];
            sceVu0CopyVector(vec, pEm->mPos);
            vec[1] = pEm->mOld[1];
            if (Adj_scr_floor_height_check_main(&DAT_004c8a60, vec, pEm->mPos, is_pos, is_norm)) {
                pEm->m4cd = 0;
                DAT_004b1fe4->m2d = 0;
                DAT_004b1fe4->m2e = 0;
                pEm->mJump_flag = 0;
                sceVu0CopyVector(pEm->mPos, is_pos);
                pEm->mSpd[0] = pEm->mSpd[1] = pEm->mSpd[2] = 0.0f;
                pEm->mAcc[0] = pEm->mAcc[1] = pEm->mAcc[2] = 0.0f;
                pEm->mpMotion_spline->mAttr &= ~8;
                Set_tbl_efc_pos(5, 0, 0x8000, pEm->mpWeapon[0]->mpMtx[3][3]);
                Set_hit_particle(pEm->mpWeapon[0]->mpMtx[3][3]);
            } else if (pEm->mPos[1] - is_pos[1] > 180.0f) {
                Dir_move(&pEm->mDir_y, DAT_004b1fe4->m14, 192);
            }
        }
        com_attack_param_set((classCHARACTER *)pEm);
        if (pEm->mpMotion_spline->end_check(0)) {
            DAT_004b1fe4->m8 = 0;
        }
        pEm->mCondition |= 0x40000000;
        break;
    }
    pEm->mCondition2 |= 0x2000000000000UL;
}

#endif
