// Recovered from wep_opt.cpp: Wp0e_prog at 0x2709b0, 3052 bytes.
// group3 clean C

#ifndef RECOVERED_WP0E_PROG_CPP
#define RECOVERED_WP0E_PROG_CPP

// Wp0e_prog at 0x2709b0, 3052 bytes: a 6-joint chain weapon, the short
// twin of Wp05_prog (0x273ae0). The grav = 0.0f under the first seq_get
// test is dead (overwritten below) but keeps retail's unused and of the
// seq_get result; an empty if or an unused local drops it.

#include "include/vu0.h"

class classADJ_OBJ;
class classADJ_SCR_MAN;
class classEFFECT;
class classMOTION_SPLINE;

struct ADJ_RESULT {
    unsigned char _pad_0[0x40];
    float mPos[4];                  // +0x40
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0xb0 - 0x28];
    short mRot[3];                  // +0xb0
    unsigned char _pad_b6[0x21c - 0xb6];
    classMOTION_SPLINE *mpMotion;   // +0x21c
};

struct _JNT_WK {
    sceVu0FMATRIX mMat;             // +0x0
    sceVu0FMATRIX mLmat;            // +0x40
    unsigned char _pad_80[0x50];
    sceVu0FMATRIX *mpParent_mat;    // +0xd0
    unsigned char _pad_d4[0xc];
};

struct WP0E_FREE {
    float spd[8][4];                // +0x0
    signed char ground_flag[8];     // +0x80
    signed char ground_flag_old[8]; // +0x88
};

class classWEAPON {
public:
    unsigned char _pad_0[0x50];
    unsigned int mDisp_flag;        // +0x50
    unsigned char _pad_54[0x60 - 0x54];
    sceVu0FMATRIX mRoot_mat;        // +0x60
    sceVu0FVECTOR mPos_old;         // +0xa0
    short mRot[3];                  // +0xb0
    unsigned char _pad_b6[4];
    unsigned short mJoint_num;      // +0xba
    unsigned char _pad_bc[0xd0 - 0xbc];
    _JNT_WK *mpJoint;               // +0xd0
    unsigned char _pad_d4[0xc];
    sceVu0FMATRIX *mpWmat;          // +0xe0
    unsigned char _pad_e4[0x280 - 0xe4];
    int mAdj;                       // +0x280 (classADJ_OBJ)
    ADJ_RESULT *mpAdj_result;       // +0x284
    unsigned char _pad_288[4];
    unsigned int mAdj_flag;         // +0x28c
    unsigned char _pad_290[0x384 - 0x290];
    classCHARACTER *mpOwner;        // +0x384
    unsigned char _pad_388[0x397 - 0x388];
    signed char mParent_jnt_status; // +0x397
    signed char mParent_jnt_status_old; // +0x398
    unsigned char _pad_399[0x3e1 - 0x399];
    signed char mWep_hit_set_flag;  // +0x3e1
    unsigned char _pad_3e2[0x530 - 0x3e2];
    WP0E_FREE *mpFree;              // +0x530
};

extern float DAT_004594b0[8];
extern float DAT_004594d0[8];
extern float DAT_004232f0[4096];
extern classADJ_SCR_MAN *DAT_004bd960;

extern "C" classEFFECT *Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void prepare(classADJ_OBJ *);
extern "C" void Vu0_make_matrix_XYZ_ntrans(sceVu0FMATRIX, short *);
extern "C" void Vu0_make_matrix_Y(sceVu0FMATRIX, short);
extern "C" int height_pos_calc(classWEAPON *, float *, float *);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" float Vu0_vector_length(float *);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" int Obj_adjust(classADJ_OBJ *, unsigned int);
extern "C" float FUN_0011f840(float, float);
extern "C" int Dir_value_get(int);
extern "C" void scr_hit_se_set(classWEAPON *, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

inline float SIN(short a) { return DAT_004232f0[a & 0xfff]; }
inline float COS(short a) { return DAT_004232f0[(a + 1024) & 0xfff]; }

void Wp0e_prog(classWEAPON *pWep)
{
    WP0E_FREE *pWf;
    classCHARACTER *pParent;
    float pos_now[8][4];
    float pos_old[8][4];
    sceVu0FVECTOR pos;
    sceVu0FVECTOR sub;
    sceVu0FVECTOR norm;
    sceVu0FVECTOR norm2;
    sceVu0FVECTOR spring_pos;
    sceVu0FMATRIX mat;
    sceVu0FMATRIX *pWmat;
    sceVu0FMATRIX *pWmat_p;
    _JNT_WK *pJnt;
    float floor_y0[8];
    float len;
    float grav;
    int count0;
    int count1;
    int dir_y0;
    int dir_y1;
    int dir_y2;
    int scr_adj_flag;

    pWf = pWep->mpFree;
    pParent = pWep->mpOwner;
    scr_adj_flag = 0;
    if (pWep->mParent_jnt_status == 9) {
        if (pWep->mParent_jnt_status_old != 9) {
            pWep->mDisp_flag &= ~0x40;
            Set_all_tbl_efc_pos(39, 1024, pWep->mpWmat[0][3]);
        }
        return;
    }
    prepare((classADJ_OBJ *)&pWep->mAdj);
    Vu0_make_matrix_XYZ_ntrans(pWep->mRoot_mat, pWep->mRot);
    pWep->mRoot_mat[3][3] = 1.0f;
    for (count0 = 0; count0 < pWep->mJoint_num; count0++) {
        pWmat = &pWep->mpWmat[count0];
        sceVu0CopyVector(pos_old[count0], (*pWmat)[3]);
        pWf->ground_flag_old[count0] = pWf->ground_flag[count0];
    }
    for (count0 = 0; count0 < 2; count0++) {
        pJnt = &pWep->mpJoint[count0];
        pWmat = &pWep->mpWmat[count0];
        sceVu0MulMatrix(*pWmat, *pJnt->mpParent_mat, pJnt->mMat);
        Vu0CopyVectorMove(pos_now[count0], (*pWmat)[3]);
    }
    for (count0 = 2; count0 < 6; count0++) {
        if (pWep->mParent_jnt_status == 2 && (seq_get(pWep->mpOwner->mpMotion, 0) & 0x4000000)) {
            grav = 0.0f;
        }
        if (pWep->mParent_jnt_status == 2 && (seq_get(pWep->mpOwner->mpMotion, 0) & 0x10000000)) {
            grav = -1.0f;
        } else if (count0 != 5) {
            grav = -3.6f;
        } else {
            grav = -5.6f;
        }
        pWf->spd[count0][1] += grav;
        sceVu0AddVector(pos_now[count0], pos_old[count0], pWf->spd[count0]);
        pos_now[count0][1] -= 0.5f * grav;
    }
    for (count0 = 2; count0 < 6; count0++) {
        pos[0] = pos_now[count0][0];
        pos[1] = pos_now[count0][1] + 20.0f;
        pos[2] = pos_now[count0][2];
        pos[3] = 1.0f;
        if (height_pos_calc(pWep, pos, &floor_y0[count0])) {
            if (pos_now[count0][1] - floor_y0[count0] > 3.0f + DAT_004594b0[count0]) {
                sceVu0SubVector(sub, pos_now[count0 - 1], pos_now[count0 - 2]);
                sceVu0Normalize(norm, sub);
                sceVu0ScaleVector(spring_pos, norm, DAT_004594d0[count0]);
                sceVu0AddVector(spring_pos, spring_pos, pos_now[count0 - 1]);
                sceVu0SubVector(spring_pos, spring_pos, pos_now[count0]);
                if (pParent == 0 || (classCHARACTER *)pWep == pParent || !(seq_get(pParent->mpMotion, 0) & 0x4000000)) {
                    sceVu0ScaleVector(spring_pos, spring_pos, 0.01f);
                } else {
                    sceVu0ScaleVector(spring_pos, spring_pos, 0.2f);
                }
                spring_pos[3] = 0.0f;
                sceVu0AddVector(pos_now[count0], pos_now[count0], spring_pos);
            }
        }
    }
    for (count0 = 0; count0 < 3; count0++) {
        for (count1 = 2; count1 < 6; count1++) {
            sceVu0SubVector(sub, pos_now[count1], pos_now[count1 - 1]);
            sceVu0Normalize(norm, sub);
            len = Vu0_vector_length(sub) - DAT_004594d0[count1];
            if (count1 == 2 && pParent != 0) {
                sceVu0ScaleVector(sub, norm, len);
                sceVu0SubVector(pos_now[count1], pos_now[count1], sub);
            } else {
                sceVu0ScaleVector(sub, norm, len * (0.2f + 0.04f * count1));
                sceVu0AddVector(pos_now[count1 - 1], pos_now[count1 - 1], sub);
                sceVu0ScaleVector(sub, norm, len * (1.0f - (0.2f + 0.04f * count1)));
                sceVu0SubVector(pos_now[count1], pos_now[count1], sub);
            }
            pWep->mAdj_flag &= ~1;
            if (pWep->mParent_jnt_status == 2 && !(pWep->mpOwner->mCondition & 0x80) && count0 == 0 && count1 == 5) {
                Vu0CopyVectorMove(pos, pWep->mRoot_mat[3]);
                Vu0CopyVectorMove(pWep->mRoot_mat[3], pos_now[count1]);
                if (Obj_adjust((classADJ_OBJ *)&pWep->mAdj, 0)) {
                    pos_now[count1][0] -= 0.5f * (pos_now[count1][0] - pWep->mpAdj_result->mPos[0]);
                    pos_now[count1][2] -= 0.5f * (pos_now[count1][2] - pWep->mpAdj_result->mPos[2]);
                }
                Vu0CopyVectorMove(pWep->mRoot_mat[3], pos);
            }
            pWep->mAdj_flag |= 1;
            if (pWep->mParent_jnt_status != 2 || !(seq_get(pWep->mpOwner->mpMotion, 0) & 0x10000000)) {
                if (count1 == 5 || pWep->mParent_jnt_status != 2) {
                    if (count1 == 5 && pParent == 0) {
                        if (Adj_scr_line_check(DAT_004bd960, 5, pos_now[5], pos_old[5], 0, norm)) {
                            Vu0CopyVectorMove(norm2, norm);
                            scr_adj_flag = 1;
                        }
                    }
                }
                if (floor_y0[count1] != -3.4028235e38f) {
                    if (pos_now[count1][1] < floor_y0[count1] + DAT_004594b0[count1]) {
                        if (pWf->spd[count1][1] > -11.2f) {
                            pos_now[count1][1] = floor_y0[count1] + DAT_004594b0[count1];
                        } else {
                            pos_now[count1][1] = -0.8f * pWf->spd[count1][1] + (floor_y0[count1] + DAT_004594b0[count1]);
                        }
                    }
                }
            }
        }
    }
    for (count0 = 2; count0 < 6; count0++) {
        if (pWep->mParent_jnt_status == 2 && (seq_get(pWep->mpOwner->mpMotion, 0) & 0x4000000)) {
            pWf->ground_flag[count0] = 0;
            sceVu0SubVector(sub, pos_now[count0], pos_old[count0]);
            Vu0_make_matrix_Y(mat, -pWep->mpOwner->mRot[1]);
            sceVu0ApplyMatrix(sub, mat, sub);
            sceVu0ScaleVector(sub, sub, 1.16f);
            sub[0] = 0.0f;
            Vu0_make_matrix_Y(mat, pWep->mpOwner->mRot[1]);
            sceVu0ApplyMatrix(pWf->spd[count0], mat, sub);
            pWf->spd[count0][3] = 0.0f;
        } else {
            pWf->ground_flag[count0] = 1;
            if (floor_y0[count0] != -3.4028235e38f) {
                if (pos_now[count0][1] - floor_y0[count0] > 3.0f + DAT_004594b0[count0]) {
                    pWf->ground_flag[count0] = 0;
                }
            } else {
                pWf->ground_flag[count0] = 0;
            }
            if (pWf->ground_flag[count0]) {
                if (pWep->mParent_jnt_status == 2) {
                    sceVu0SubVector(sub, pos_now[count0], pos_old[count0]);
                    sceVu0ScaleVector(pWf->spd[count0], sub, 0.1f);
                } else {
                    pWf->spd[count0][0] = 0.0f;
                    pWf->spd[count0][1] = 0.0f;
                    pWf->spd[count0][2] = 0.0f;
                }
                pWf->spd[count0][3] = 0.0f;
            } else {
                sceVu0SubVector(sub, pos_now[count0], pos_old[count0]);
                sceVu0ScaleVector(pWf->spd[count0], sub, 0.9f);
                pWf->spd[count0][3] = 0.0f;
            }
        }
    }
    if (scr_adj_flag && !pWf->ground_flag[5]) {
        len = Vu0_vector_length(pWf->spd[5]);
        dir_y0 = (int)(651.8986f * FUN_0011f840(norm2[0], norm2[2])) & 0xfff;
        dir_y1 = (int)(651.8986f * FUN_0011f840(pWf->spd[5][0], pWf->spd[5][2])) & 0xfff;
        if (ABS(dir_y2 = Dir_value_get(dir_y0 - dir_y1)) > 1024) {
            dir_y1 = (dir_y0 + dir_y2 + 2048) & 0xfff;
            pWf->spd[5][0] = len * SIN(dir_y1);
            pWf->spd[5][2] = len * COS(dir_y1);
            if (len > 20.0f) {
                scr_hit_se_set(pWep, 0);
            }
        }
    }
    for (count0 = 2; count0 < 6; count0++) {
        pJnt = &pWep->mpJoint[count0];
        pWmat = &pWep->mpWmat[count0];
        pWmat_p = pJnt->mpParent_mat;
        Vu0CopyVectorMove((*pWmat)[3], pos_now[count0]);
        if (pWf->ground_flag[count0]) {
            (*pWmat)[1][0] = 0.0f;
            (*pWmat)[1][1] = 1.0f;
            (*pWmat)[1][2] = 0.0f;
            (*pWmat)[1][3] = 0.0f;
        } else {
            Vu0CopyVectorMove((*pWmat)[1], (*pWmat_p)[1]);
        }
    }
    pWep->mWep_hit_set_flag = 0;
}

#endif
