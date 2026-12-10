// Recovered from wep_opt.cpp: Wp12_prog at 0x26f0d0, 2352 bytes.
// group3 clean C

#ifndef RECOVERED_WP12_PROG_CPP
#define RECOVERED_WP12_PROG_CPP

// Wp12_prog at 0x26f0d0, 2352 bytes: a 9-joint chain weapon, built like
// Wp0e_prog (0x2709b0) and Wp05_prog (0x273ae0).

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

struct WP12_FREE {
    float spd[9][4];                // +0x0
    signed char ground_flag[9];     // +0x90
    signed char ground_flag_old[9]; // +0x99
};

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0xc - 1];
    float *mpPos;                   // +0xc
    unsigned char _pad_10[0x78 - 0x10];
    unsigned long mAttr;            // +0x78
};

class classHIT;
class classHIT_MAN;
class classADJ_SCR_LINE;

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
    unsigned char _pad_3e2[0x3f0 - 0x3e2];
    int mScr_line;                  // +0x3f0 (classADJ_SCR_LINE)
    unsigned char _pad_3f4[0x4b0 - 0x3f4];
    int mHit;                       // +0x4b0 (classHIT)
    unsigned char _pad_4b4[0x530 - 0x4b4];
    WP12_FREE *mpFree;              // +0x530
};

extern float DAT_00459510[9];
extern float DAT_00459540[9];
extern classHIT_MAN DAT_004b1c08 __attribute__((section(".sdata")));

extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" void se_call(unsigned int, classWEAPON *, float *, unsigned int, signed char, unsigned char);
extern "C" void prepare(classADJ_OBJ *);
extern "C" void Vu0_make_matrix_XYZ_ntrans(sceVu0FMATRIX, short *);
extern "C" int floor_check_pos(classADJ_SCR_LINE *, float *, float *);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" float Vu0_vector_length(float *);
extern "C" void all_param_clear(classHIT *);
extern "C" HIT_WORK *hit_work_set(classHIT *, int, int, int, void *, void *, void *, void *, float, float, int, float);
extern "C" int hit_entry(classHIT_MAN *, classHIT *);

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define HIT(p) ((classHIT *)&(p)->mHit)

void Wp12_prog(classWEAPON *pWep)
{
    WP12_FREE *pWf;
    classCHARACTER *pParent;
    HIT_WORK *pHit_wk;
    float pos_now[9][4];
    float pos_old[9][4];
    sceVu0FVECTOR pos;
    sceVu0FVECTOR sub;
    sceVu0FVECTOR norm;
    sceVu0FVECTOR spring_pos;
    sceVu0FMATRIX *pWmat;
    sceVu0FMATRIX *pWmat_p;
    _JNT_WK *pJnt;
    float len;
    float grav;
    int count0;
    int count1;
    float floor_y;

    pWf = pWep->mpFree;
    pParent = pWep->mpOwner;
    if (pWep->mParent_jnt_status == 9) {
        if (pWep->mParent_jnt_status_old != 9) {
            pWep->mDisp_flag &= ~0x40;
        }
        return;
    }
    prepare((classADJ_OBJ *)&pWep->mAdj);
    Vu0_make_matrix_XYZ_ntrans(pWep->mRoot_mat, pWep->mRot);
    pWep->mRoot_mat[3][3] = 1.0f;
    for (count0 = 0; count0 < 8; count0++) {
        pHit_wk = get_hit_work_adr(HIT(pWep), count0);
        if (pHit_wk && pHit_wk->mFlag && (pHit_wk->mAttr & 0x8000000000000000ULL) && (pHit_wk->mAttr & 0xf0000000000000ULL)) {
            se_call(0x18120600, pWep, pHit_wk->mpPos, 0, 0, 0);
            break;
        }
    }
    pos[0] = pWep->mRoot_mat[3][0];
    pos[1] = pWep->mRoot_mat[3][1] + 20.0f;
    pos[2] = pWep->mRoot_mat[3][2];
    pos[3] = 1.0f;
    if (!floor_check_pos((classADJ_SCR_LINE *)&pWep->mScr_line, pos, &floor_y)) {
        floor_y = pWep->mRoot_mat[3][1];
    }
    for (count0 = 0; count0 < pWep->mJoint_num; count0++) {
        pWmat = &pWep->mpWmat[count0];
        sceVu0CopyVector(pos_old[count0], (*pWmat)[3]);
        pWf->ground_flag_old[count0] = pWf->ground_flag[count0];
    }
    for (count0 = 0; count0 < 3; count0++) {
        pJnt = &pWep->mpJoint[count0];
        pWmat = &pWep->mpWmat[count0];
        sceVu0MulMatrix(*pWmat, *pJnt->mpParent_mat, pJnt->mMat);
        Vu0CopyVectorMove(pos_now[count0], (*pWmat)[3]);
    }
    for (count0 = 3; count0 < 9; count0++) {
        grav = -0.08f;
        pWf->spd[count0][1] += grav;
        sceVu0AddVector(pos_now[count0], pos_old[count0], pWf->spd[count0]);
        pos_now[count0][1] -= 0.5f * grav;
    }
    for (count0 = 4; count0 < 9; count0++) {
        if (ABS(pos_now[count0][1] - floor_y) >= 3.0f + DAT_00459510[count0]) {
            sceVu0SubVector(sub, pos_now[count0 - 1], pos_now[count0 - 2]);
            sceVu0Normalize(norm, sub);
            sceVu0ScaleVector(spring_pos, norm, DAT_00459540[count0]);
            sceVu0AddVector(spring_pos, spring_pos, pos_now[count0 - 1]);
            sceVu0SubVector(spring_pos, spring_pos, pos_now[count0]);
            if (pParent == 0 || (classCHARACTER *)pWep == pParent || !(seq_get(pParent->mpMotion, 0) & 0x8000000)) {
                sceVu0ScaleVector(spring_pos, spring_pos, 0.01f);
            } else {
                sceVu0ScaleVector(spring_pos, spring_pos, 0.2f);
            }
            spring_pos[3] = 0.0f;
            sceVu0AddVector(pos_now[count0], pos_now[count0], spring_pos);
        }
    }
    for (count0 = 0; count0 < 3; count0++) {
        for (count1 = 3; count1 < 9; count1++) {
            if (pParent != 0 && (classCHARACTER *)pWep != pParent && !(seq_get(pParent->mpMotion, 0) & 0x8000000)) {
                if (count1 == 6) {
                    Vu0CopyVectorMove(pos_now[6], pos_now[0]);
                }
            }
            sceVu0SubVector(sub, pos_now[count1], pos_now[count1 - 1]);
            sceVu0Normalize(norm, sub);
            len = Vu0_vector_length(sub) - DAT_00459540[count1];
            if (count1 == 2 && pParent != 0) {
                sceVu0ScaleVector(sub, norm, len);
                sceVu0SubVector(pos_now[count1], pos_now[count1], sub);
            } else {
                sceVu0ScaleVector(sub, norm, len * (0.2f + 0.04f * count1));
                sceVu0AddVector(pos_now[count1 - 1], pos_now[count1 - 1], sub);
                sceVu0ScaleVector(sub, norm, len * (1.0f - (0.2f + 0.04f * count1)));
                sceVu0SubVector(pos_now[count1], pos_now[count1], sub);
            }
            if (pWep->mParent_jnt_status != 2) {
                if (pos_now[count1][1] < floor_y + DAT_00459510[count1]) {
                    if (pWf->spd[count1][1] > -1.6f) {
                        pos_now[count1][1] = floor_y + DAT_00459510[count1];
                    } else {
                        pos_now[count1][1] = (floor_y + DAT_00459510[count1]) + -0.8f * pWf->spd[count1][1];
                    }
                }
            }
        }
    }
    for (count0 = 3; count0 < 9; count0++) {
        pWf->ground_flag[count0] = 1;
        if (pos_now[count0][1] - floor_y > 3.0f + DAT_00459510[count0]) {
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
    for (count0 = 3; count0 < 9; count0++) {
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
    all_param_clear(HIT(pWep));
    if (pWep->mParent_jnt_status == 2 && (seq_get(pParent->mpMotion, 0) & 0x80000000)) {
        if (Vu0_vector_length(pWf->spd[8]) > 10.0f) {
            for (count0 = 0; count0 < 8; count0++) {
                hit_work_set(HIT(pWep), count0, 7, (int)pParent, &pos_now[8 - count0], &pos_now[8 - count0],
                             &pos_old[8 - count0], &pos_old[8 - count0], 30.0f, 30.0f, 1, 3.0f);
            }
            hit_entry(&DAT_004b1c08, HIT(pWep));
        }
    }
    pWep->mWep_hit_set_flag = 0;
}

#endif
