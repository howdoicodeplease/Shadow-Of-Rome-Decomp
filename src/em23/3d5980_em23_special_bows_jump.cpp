// Recovered from em23.cpp: em23_special_bows_jump at 0x3d5980, 1384 bytes.
// em23_special_bows_jump

#ifndef RECOVERED_EM23_SPECIAL_BOWS_JUMP_CPP
#define RECOVERED_EM23_SPECIAL_BOWS_JUMP_CPP

// em23_special_bows_jump at 0x3d5980, 1384 bytes.

#include "include/vu0.h"

class classCHARACTER;
class classENEMY_PLOT;
class classPLAYER;
class classWORK_MAN;
struct EMPLOT_INDICATE_AREA_WORK;
struct EMPLOT_EMR_COURSE_WORK;

struct EMPLOT_EMR_NODE_WORK {
    unsigned char _pad_0[0x20];
    sceVu0FVECTOR pos;             // +0x20
};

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
    unsigned char m9;              // +0x09
    unsigned char _pad_a[0x14 - 0xa];
    short m14;                     // +0x14
    unsigned char _pad_16[0x2d - 0x16];
    unsigned char m2d;             // +0x2d
    unsigned char m2e;             // +0x2e
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;                  // +0x001
    unsigned char mId;                     // +0x002
    unsigned char _pad_3[0x90 - 3];
    sceVu0FVECTOR mPos;                    // +0x090
    sceVu0FVECTOR mOld;                    // +0x0a0
    unsigned char _pad_b0[2];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpMtx)[4][4];                  // +0x0e0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE * mpMotion_spline;  // +0x21c
    unsigned char _pad_220[0x240 - 0x220];
    float mSpd_x;                          // +0x240
    float mSpd_y;                          // +0x244
    float mSpd_z;                          // +0x248
    unsigned char _pad_24c[4];
    float mRate_x;                         // +0x250
    float mRate_y;                         // +0x254
    float mRate_z;                         // +0x258
    unsigned char _pad_25c[0x4c8 - 0x25c];
    signed char mJump_flag;                // +0x4c8
    unsigned char _pad_4c9[4];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x730 - 0x4ce];
    signed char mAdj_off_flag;             // +0x730
    unsigned char _pad_731[0x738 - 0x731];
    unsigned char mEmnpc_rno0;             // +0x738
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char mEmnpc_rno2;             // +0x73a
    unsigned char mEmnpc_rno3;             // +0x73b
};

extern EM23_SHARE * DAT_004b1fe4 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern classENEMY_PLOT DAT_00556a10;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" EMPLOT_INDICATE_AREA_WORK * indicate_area_check(classENEMY_PLOT *, float *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void se_call_setid_com(unsigned int, void *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" EMPLOT_EMR_COURSE_WORK * course_work_get_id(classENEMY_PLOT *, int);
extern "C" EMPLOT_EMR_NODE_WORK * node_work_get_id(classENEMY_PLOT *, EMPLOT_EMR_COURSE_WORK *, int);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_ck(short, short, short);
extern "C" int Dir_move(short *, short, short);
extern "C" float Vu0_distance(float *, float *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" float weapon_throw_spd_calc2(classEMNPC_CORE *, float *, float *, float, float, float, float, float, float *, int *);
extern "C" float sqrtf(float);

void em23_special_bows_jump(classEMNPC_CORE * pEm)
{
    EMPLOT_EMR_COURSE_WORK * pEcw;
    EMPLOT_EMR_NODE_WORK * pEnw;
    short dir;

    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    sceVu0FVECTOR bows_pos = {550.0f, 410.0f, -7290.0f, 1.0f};

    switch (pEm->mEmnpc_rno3) {
    case 0:
        pEm->mEmnpc_rno3++;
        DAT_004b1fe4->m2d = 1;
        DAT_004b1fe4->m2e = 0;
        DAT_004b1fe4->m8 = 1;
        pEm->mMuteki_flag = -1;
        if (indicate_area_check(&DAT_00556a10, pEm->mPos, 0, 1)) {
            pEm->mEmnpc_rno3 = 10;
            com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 176);
            pEm->mpMotion_spline->set(2786, 0);
            se_call_setid_com(0x28230900, pEm, pEm->mGroup, pEm->mId, pEm->mpMtx[10][3], 0, 0, 0);
            break;
        }
        pEcw = course_work_get_id(&DAT_00556a10, 0);
        pEnw = node_work_get_id(&DAT_00556a10, pEcw, 0);
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pEnw->pos[0], pEnw->pos[2]);
        if ((short)Dir_ck(pEm->mDir_y, dir, 2560) == 0) {
            pEm->mEmnpc_rno3 = 2;
            com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 189);
            pEm->mpMotion_spline->set(2662, 64);
        } else {
            pEm->mEmnpc_rno3 = 1;
            com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 189);
            pEm->mpMotion_spline->set(2563, 64);
        }
        break;
    case 1:
        if (pEm->mpMotion_spline->end_check(0)) {
            pEm->mEmnpc_rno3 = 2;
            com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 189);
            pEm->mpMotion_spline->set(2662, 64);
        }
        break;
    case 2:
        pEcw = course_work_get_id(&DAT_00556a10, 0);
        pEnw = node_work_get_id(&DAT_00556a10, pEcw, 0);
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pEnw->pos[0], pEnw->pos[2]);
        Dir_move(&pEm->mDir_y, dir, 48);
        if (Vu0_distance(pEm->mPos, pEnw->pos) < 200.0f) {
            pEm->mEmnpc_rno3 = 10;
            com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 176);
            pEm->mpMotion_spline->set(2786, 0);
            se_call_setid_com(0x28230900, pEm, pEm->mGroup, pEm->mId, pEm->mpMtx[10][3], 0, 0, 0);
        }
        break;
    case 10:
        DAT_004b1fe4->m14 = (Dir_get(pEm->mPos[0], pEm->mPos[2], bows_pos[0], bows_pos[2]) + 2048) & 0xfff;
        Dir_move(&pEm->mDir_y, DAT_004b1fe4->m14, 96);
        if (frame_no_get(pEm->mpMotion_spline, 0) >= 8) {
            pEm->mEmnpc_rno3++;
            pEm->mJump_flag = 1;
            pEm->mSpd_x = (bows_pos[0] - pEm->mPos[0]) / 26.0f;
            pEm->mSpd_z = (bows_pos[2] - pEm->mPos[2]) / 26.0f;
            pEm->mSpd_y = weapon_throw_spd_calc2(pEm, pEm->mPos, bows_pos,
                sqrtf(pEm->mSpd_x * pEm->mSpd_x + pEm->mSpd_z * pEm->mSpd_z),
                0.8f, 0.0f, 0.0f, 3.4028235e38f, 0, 0);
            pEm->mRate_x = 0.0f;
            pEm->mRate_y = -0.8f;
            pEm->mRate_z = 0.0f;
            pEm->mpMotion_spline->mAttr |= 8;
        }
        break;
    case 11:
        Dir_move(&pEm->mDir_y, DAT_004b1fe4->m14, 192);
        if (frame_no_get(pEm->mpMotion_spline, 0) >= 34) {
            pEm->mEmnpc_rno3++;
            pEm->mJump_flag = 0;
            pEm->mSpd_z = 0.0f;
            pEm->mSpd_y = 0.0f;
            pEm->mSpd_x = 0.0f;
            pEm->mRate_z = 0.0f;
            pEm->mRate_y = 0.0f;
            pEm->mRate_x = 0.0f;
            pEm->mPos[0] = bows_pos[0];
            pEm->mPos[1] = bows_pos[1];
            pEm->mPos[2] = bows_pos[2];
        } else {
            pEm->mPos[0] += pEm->mSpd_x;
            pEm->mPos[1] += pEm->mSpd_y;
            pEm->mPos[2] += pEm->mSpd_z;
            pEm->mSpd_x += pEm->mRate_x;
            pEm->mSpd_y += pEm->mRate_y;
            pEm->mSpd_z += pEm->mRate_z;
        }
    case 12:
        if (pEm->mpMotion_spline->end_check(0)) {
            DAT_004b1fe4->m9 = 55;
            *(unsigned int *)&pEm->mEmnpc_rno0 = 0x702;
        }
        break;
    }
    pEm->mAdj_off_flag |= 7;
}

#endif
