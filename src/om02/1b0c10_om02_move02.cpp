// Recovered from om02.cpp: om02_move02 at 0x1b0c10, 2024 bytes.

// om02_move02 at 0x1b0c10, 2024 bytes.
// Om02 throwing-arm state machine. State 0 starts the throw: it plays the
// launch sound, aims the thrown object along the arm's angles (at a found
// target, or 2200 ahead clipped against the scene lines) and sets its
// speed. Each later state swings the arm joints. State 4 counts down and
// returns 1 when done.

#ifndef RECOVERED_OM02_MOVE02_CPP
#define RECOVERED_OM02_MOVE02_CPP

#include "include/vu0.h"

class classSCREEN_EFFECT {
public:
    void quake_on(unsigned char type, unsigned short a, unsigned short b, unsigned short time);
};

class classADJ_SCR_MAN;

struct ACT_ATR_PARAM;

class classACT_ATR {
public:
    int hit_attribute_change(ACT_ATR_PARAM *pParam, unsigned char a, unsigned char b);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x1b];
    unsigned char m1b;              // +0x1b
    unsigned char _pad_1c[0x74];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x1a0];
    sceVu0FVECTOR mSpd;             // +0x240
    unsigned char _pad_250[4];
    float mGrav;                    // +0x254
};

class classCHARACTER {
public:
    classOBJ_MODEL *weapon_throw_search(float *pos, short ang);
    float weapon_throw_spd_calc2(float *pos, float *tgt, float spd, float grav, float a, float b, float max,
                                 float *out, int *flag);
};

struct _JNT_WK {
    sceVu0FMATRIX mMat;             // +0x0
    unsigned char _pad_40[0x80];
    short mRot_x;                   // +0xc0
    short mRot_y;                   // +0xc2
    unsigned char _pad_c4[0x1c];
};

struct OM02_FREE {
    unsigned char m0;               // +0x00
    unsigned char m1;               // +0x01
    unsigned short m2;              // +0x02
    unsigned short m4;              // +0x04
    unsigned short m6;              // +0x06
    classOBJ_MODEL *mpWep;          // +0x08
    ACT_ATR_PARAM *mpAhp;           // +0x0c
};

class classOM {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x78];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x30];
    _JNT_WK *mpJnt;                 // +0xd0
    unsigned char _pad_d4[0x19c];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x50e];
    OM02_FREE mFree;                // +0x780
};

class classPLAYER : public classCHARACTER {
};

extern classACT_ATR DAT_004e8080;
extern classSCREEN_EFFECT DAT_004e6980;
extern classPLAYER *DAT_004e6e60;
extern classADJ_SCR_MAN *DAT_004bd960;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0,
             unsigned char Par1);
extern "C" float sinf(float);
extern "C" float cosf(float);
void Vu0_make_matrix_XY(float (*mat)[4], short x, short y);
int Adj_scr_line_check(classADJ_SCR_MAN *pMan, unsigned int flag, float *v0, float *v1, void *cross, void *nrm);
void Set_sandsmoke(float *pos, unsigned int type);
void Om_jnt_make_matrix(_JNT_WK *pJnt);

static inline int om02_throw_tgt_get(float *tgt, float *pos, short x, short y)
{
    sceVu0FVECTOR vec = {0.0f, 0.0f, 0.0f, 1.0f};
    sceVu0FVECTOR cross;
    sceVu0FVECTOR nrm;
    sceVu0FMATRIX mat;
    int flag;

    vec[2] = 2200.0f;
    Vu0_make_matrix_XY(mat, x, y);
    sceVu0ApplyMatrix(vec, mat, vec);
    sceVu0AddVector(vec, vec, pos);
    if (Adj_scr_line_check(DAT_004bd960, 263, vec, pos, cross, nrm) == 0) {
        flag = 0;
        sceVu0CopyVector(tgt, vec);
    } else {
        flag = 1;
        sceVu0CopyVector(tgt, cross);
    }
    return flag;
}

int om02_move02(classOM *pOm)
{
    OM02_FREE *pOf;
    _JNT_WK *pJnt;
    int ret;
    float pow;
    classOBJ_MODEL *pObj;
    classPLAYER *pPl;
    classOBJ_MODEL *pThrow;
    sceVu0FVECTOR throw_pos;
    sceVu0FVECTOR tgt_pos;

    pPl = DAT_004e6e60;
    pOf = &pOm->mFree;
    pJnt = pOm->mpJnt;
    pObj = pOf->mpWep;
    ret = 0;
    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3 = 1;
        pOm->mTimer0 = 0;
        pJnt[2].mRot_x = 0;
        pJnt[3].mRot_x = 0;
        pOm->mFree.m0 = 0;
        se_call(0x9020b00, (unsigned int)pOm, pOm->mPos, 0, 0, 0);
        pow = 30.0f * cosf(3.1415927f * (float)(unsigned int)pOm->mFree.m2 / 2048.0f);
        pObj->mSpd[0] = pow * sinf(3.1415927f * (float)(unsigned int)pOm->mFree.m6 / 2048.0f);
        pObj->mSpd[2] = pow * cosf(3.1415927f * (float)(unsigned int)pOm->mFree.m6 / 2048.0f);
        sceVu0CopyVector(throw_pos, pOm->mPos);
        throw_pos[1] += 300.0f;
        pThrow = pPl->weapon_throw_search(throw_pos, pOm->mFree.m6);
        if (pThrow != 0) {
            sceVu0CopyVector(tgt_pos, pThrow->mPos);
            tgt_pos[1] += 100.0f;
            pow = pPl->weapon_throw_spd_calc2(throw_pos, tgt_pos, pow, 0.65f, 0.0f, 0.0f, 2200.0f, 0, 0);
        } else {
            om02_throw_tgt_get(tgt_pos, throw_pos, pOm->mFree.m2, pOm->mFree.m6);
            pow = pPl->weapon_throw_spd_calc2(throw_pos, tgt_pos, pow, 0.65f, 0.0f, 0.0f, 2200.0f, 0, 0);
        }
        pObj->mSpd[1] = pow;
        pObj->mGrav = -0.65f;
    case 1:
        pOm->mFree.m0 += 3;
        if (pOm->mFree.m0 > 240) {
            pOm->mFree.m0 = 240;
        }
        pJnt[2].mRot_x += (short)(pOm->mFree.m0 >> 1);
        pJnt[3].mRot_x += (short)(pOm->mFree.m0 >> 1);
        if (pJnt[2].mRot_x >= 896) {
            pOm->mRno3 = 2;
            pOm->mTimer0 = 0;
            pObj->m1b = 1;
            Set_sandsmoke(pJnt[2].mMat[3], 2);
        }
        break;
    case 2:
        pJnt[2].mRot_x += 64;
        pJnt[3].mRot_x += 64;
        if (pJnt[2].mRot_x >= 960) {
            pOm->mFree.m0 = 0;
            DAT_004e6980.quake_on(0, 0, 256, 30);
            pOm->mRno3 = 5;
            pOm->mTimer0 = 0;
            pJnt[2].mRot_x = 896;
            pJnt[3].mRot_x = 896;
        }
        break;
    case 3:
        pOm->mTimer0++;
        if (pOm->mTimer0 > 90) {
            pOm->mRno3 = 4;
            pOm->mTimer0 = 90;
            pJnt[2].mRot_x = 896;
            pJnt[0].mMat[3][2] = 0.0f;
        } else {
            pJnt[2].mRot_x = 896.0f + 0.4f * ((float)(90 - pOm->mTimer0) * sinf((float)(pOm->mTimer0 * 300)));
            pJnt[0].mMat[3][2] = 0.04f * ((float)(90 - pOm->mTimer0) * sinf((float)(pOm->mTimer0 * 300)));
        }
        break;
    case 4:
        pOm->mTimer0--;
        if (pOf->mpAhp != 0) {
            DAT_004e8080.hit_attribute_change(pOf->mpAhp, 1, 1);
        }
        if (pOm->mTimer0 <= 0) {
            ret = 1;
        }
        break;
    case 5:
        pOm->mTimer0++;
        pOm->mFree.m0 += 2;
        if (pOm->mFree.m0 > 48) {
            pOm->mFree.m0 = 48;
        }
        pJnt[2].mRot_x -= 32;
        pJnt[3].mRot_x -= 32;
        pJnt[0].mMat[3][2] = 0.04f * ((float)(90 - pOm->mTimer0) * sinf((float)(pOm->mTimer0 * 300)));
        if (pJnt[2].mRot_x < 32) {
            pOm->mTimer0 = 0;
            pJnt[2].mRot_x = 0;
            pJnt[3].mRot_x = 0;
            pOm->mRno3 = 6;
        }
        break;
    case 6:
        pOm->mTimer0++;
        if (pOm->mTimer0 > 60) {
            pOm->mRno3 = 4;
            pOm->mTimer0 = 30;
            pJnt[2].mRot_x = 0;
            pJnt[0].mMat[3][2] = 0.0f;
        } else {
            pJnt[0].mMat[3][2] = 0.04f * ((float)(60 - pOm->mTimer0) * sinf((float)(pOm->mTimer0 * 300)));
            pJnt[0].mRot_x = 0.5f * ((float)(60 - pOm->mTimer0) * sinf((float)(pOm->mTimer0 * 300)));
            pJnt[2].mRot_x = 0.5f * ((float)(60 - pOm->mTimer0) * sinf((float)(pOm->mTimer0 * 300)));
        }
        break;
    }
    Om_jnt_make_matrix(&pJnt[2]);
    Om_jnt_make_matrix(&pJnt[3]);
    return ret;
}

#endif
