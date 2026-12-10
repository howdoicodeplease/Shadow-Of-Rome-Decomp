// Recovered from wep_opt.cpp: Wp05_prog at 0x273ae0, 4276 bytes.
// big10 clean C

// Wp05_prog at 0x273ae0, 4276 bytes.

#ifndef RECOVERED_WP05_PROG_CPP
#define RECOVERED_WP05_PROG_CPP

#include "include/vu0.h"

class classADJ_OBJ;
class classADJ_SCR_MAN;
class classEFFECT;
class classHIT;
class classHIT_MAN;
class classMOTION_SPLINE;

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x78 - 1];
    unsigned long mAttr;            // +0x78
};

struct ADJ_RESULT {
    unsigned char _pad_0[0x40];
    float mPos[4];                  // +0x40
};

class classCTRL {
public:
    unsigned char _pad_0[0x60];
    sceVu0FMATRIX mRoot_mat;        // +0x60 (row 3 is the position)
    unsigned char _pad_a0[0x10];
    short mRot[3];                  // +0xb0
    unsigned char _pad_b6[0x28c - 0xb6];
    unsigned int mAdj_flag;         // +0x28c
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x10];
    short mRot[3];                  // +0xb0
    unsigned char _pad_b6[0xe0 - 0xb6];
    sceVu0FMATRIX *mpMtx;           // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x28c - 0x220];
    unsigned int mAdj_flag;         // +0x28c
    unsigned char _pad_290[0x448 - 0x290];
    unsigned long mAttribute;       // +0x448
    unsigned char _pad_450[0x4c9 - 0x450];
    signed char mGuard_flag;        // +0x4c9
};

struct _JNT_WK {
    sceVu0FMATRIX mMat;             // +0x0
    sceVu0FMATRIX mLmat;            // +0x40
    unsigned char _pad_80[0x50];
    sceVu0FMATRIX *mpParent_mat;    // +0xd0
    unsigned char _pad_d4[0xc];
};

class WP05_FREE {
public:
    float spd[14][4];
    signed char ground_flag[14];
    signed char ground_flag_old[14];
    classCTRL *pCtrl;
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x1b - 3];
    unsigned char mFree3;           // +0x1b
    unsigned char _pad_1c[0x50 - 0x1c];
    unsigned int mDisp_flag;        // +0x50
    unsigned char _pad_54[0x60 - 0x54];
    sceVu0FMATRIX mRoot_mat;        // +0x60 (row 3 is the position)
    sceVu0FVECTOR mPos_old;         // +0xa0
    short mRot[3];                  // +0xb0
    unsigned char _pad_b6[0xd0 - 0xb6];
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
    unsigned int mOwner_id;         // +0x388
    unsigned char _pad_38c[0x395 - 0x38c];
    signed char mParent_wep_no;     // +0x395
    unsigned char _pad_396[1];
    signed char mParent_jnt_status; // +0x397
    signed char mParent_jnt_status_old; // +0x398
    unsigned char _pad_399[0x3e0 - 0x399];
    signed char mWep_hit_cancel_flag; // +0x3e0
    signed char mWep_hit_set_flag;  // +0x3e1
    unsigned char _pad_3e2[1];
    unsigned char mSecall_timer;    // +0x3e3
    unsigned char _pad_3e4[0x4b0 - 0x3e4];
    int mHit;                       // +0x4b0 (classHIT)
    unsigned char _pad_4b4[0x4f8 - 0x4b4];
    unsigned char mWep_throw_group; // +0x4f8
    unsigned char _pad_4f9[0x530 - 0x4f9];
    WP05_FREE *mpFree;              // +0x530
};

extern float DAT_00459400[12];
extern float DAT_00459430[12];
extern float DAT_004232f0[4096];
extern classADJ_SCR_MAN *DAT_004bd960;
extern float *DAT_00507e20;
extern classHIT_MAN DAT_004b1c08 __attribute__((section(".sdata")));

extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" classEFFECT *Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void Se_kill(unsigned int, classWEAPON *);
extern "C" void prepare(classADJ_OBJ *);
extern "C" void Vu0_make_matrix_XYZ_ntrans(sceVu0FMATRIX, short *);
extern "C" int height_pos_calc(classWEAPON *, float *, float *);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" float Vu0_vector_length(float *);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" int Obj_adjust(classADJ_OBJ *, unsigned int);
extern "C" unsigned int Set_chain_efc(float *);
extern "C" void se_call_setid_com(unsigned int, classWEAPON *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" float FUN_0011f840(float, float);
extern "C" int Dir_value_get(int);
extern "C" void scr_hit_se_set(classWEAPON *, int);
extern "C" void all_param_clear(classHIT *);
extern "C" HIT_WORK *hit_work_set(classHIT *, int, int, int, void *, void *, void *, void *, float, float, int, float);
extern "C" int hit_entry(classHIT_MAN *, classHIT *);
extern "C" float Fpu_distance(float *, float *);
extern "C" void se_call(unsigned int, classWEAPON *, float *, unsigned int, signed char, unsigned char);

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define HIT(p) ((classHIT *)&(p)->mHit)

inline float SIN(short a) { return DAT_004232f0[a & 0xfff]; }
inline float COS(short a) { return DAT_004232f0[(a + 1024) & 0xfff]; }

void Wp05_prog(classWEAPON *pWep)
{
    WP05_FREE *pWf;
    classCHARACTER *pParent;
    HIT_WORK *pHit_wk;
    float pos_now[14][4];
    float pos_old[14][4];
    sceVu0FVECTOR pos;
    sceVu0FVECTOR sub;
    sceVu0FVECTOR norm;
    sceVu0FVECTOR norm2;
    sceVu0FVECTOR spring_pos;
    sceVu0FMATRIX *pWmat;
    sceVu0FMATRIX *pWmat_p;
    _JNT_WK *pJnt;
    float floor_y0[14];
    float len;
    float grav;
    int count0;
    int count1;
    int dir_y0;
    int dir_y1;
    int dir_y2;
    int scr_adj_flag;
    float distance;
    sceVu0FVECTOR pl_pos;

    pWf = pWep->mpFree;
    pParent = pWep->mpOwner;
    scr_adj_flag = 0;
    if (pWep->mParent_jnt_status == 9) {
        if (pWep->mParent_jnt_status_old != 9) {
            get_hit_work_adr(HIT(pWep), 0)->mFlag = 0;
            get_hit_work_adr(HIT(pWep), 1)->mFlag = 0;
            pWep->mDisp_flag &= ~0x40;
            Set_all_tbl_efc_pos(37, 1024, pWep->mpWmat[0][3]);
            if (pWep->mId == 216) {
                pWep->mFree3 = 1;
                Se_kill(0x1ed80600, pWep);
            }
        }
        return;
    }
    prepare((classADJ_OBJ *)&pWep->mAdj);
    Vu0_make_matrix_XYZ_ntrans(pWep->mRoot_mat, pWep->mRot);
    pWep->mRoot_mat[3][3] = 1.0f;
    for (count0 = 0; count0 < 12; count0++) {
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
    for (count0 = 2; count0 < 12; count0++) {
        if (count0 != 11) {
            if (pWep->mParent_wep_no != 2) {
                grav = -1.6f;
            } else {
                grav = -7.6f;
            }
        } else {
            if (pParent != 0 && (pParent->mCondition & 0x40000000)) {
                grav = -3.6f;
            } else {
                grav = -5.6f;
            }
        }
        pWf->spd[count0][1] += grav;
        if (pWep->mParent_jnt_status == 6) {
            pWf->spd[count0][0] += (pWep->mRoot_mat[3][0] - pWep->mPos_old[0]) / 4.0f;
            pWf->spd[count0][1] += (pWep->mRoot_mat[3][1] - pWep->mPos_old[1]) / 4.0f;
            pWf->spd[count0][2] += (pWep->mRoot_mat[3][2] - pWep->mPos_old[2]) / 4.0f;
        }
        sceVu0AddVector(pos_now[count0], pos_old[count0], pWf->spd[count0]);
        pos_now[count0][1] -= 0.5f * grav;
    }
    for (count0 = 2; count0 < 12; count0++) {
        pos[0] = pos_now[count0][0];
        pos[1] = pos_now[count0][1] + 3.0f;
        pos[2] = pos_now[count0][2];
        pos[3] = 1.0f;
        if (height_pos_calc(pWep, pos, &floor_y0[count0])) {
            if (pos_now[count0][1] - floor_y0[count0] > 3.0f + DAT_00459400[count0]) {
                sceVu0SubVector(sub, pos_now[count0 - 1], pos_now[count0 - 2]);
                sceVu0Normalize(norm, sub);
                sceVu0ScaleVector(spring_pos, norm, DAT_00459430[count0]);
                sceVu0AddVector(spring_pos, spring_pos, pos_now[count0 - 1]);
                sceVu0SubVector(spring_pos, spring_pos, pos_now[count0]);
                if (pParent == 0 || (classCHARACTER *)pWep == pParent || !(seq_get(pParent->mpMotion, 0) & 0x8000000)) {
                    sceVu0ScaleVector(spring_pos, spring_pos, 0.01f);
                } else {
                    sceVu0ScaleVector(spring_pos, spring_pos, 0.28f);
                }
                spring_pos[3] = 0.0f;
                sceVu0AddVector(pos_now[count0], pos_now[count0], spring_pos);
            }
        }
    }
    for (count0 = 0; count0 < 3; count0++) {
        for (count1 = 2; count1 < 12; count1++) {
            if (pParent == 0 || ((classCHARACTER *)pWep != pParent && !(seq_get(pParent->mpMotion, 0) & 0x8000000))) {
                if (count1 == 8) {
                    if (pParent != 0 && (pParent->mGuard_flag & 0xf) == 1 && (pParent->mAttribute & 7) == 2) {
                        Vu0CopyVectorMove(pos_now[8], pParent->mpMtx[20][3]);
                    } else {
                        Vu0CopyVectorMove(pos_now[8], pos_now[0]);
                    }
                }
            }
            sceVu0SubVector(sub, pos_now[count1], pos_now[count1 - 1]);
            sceVu0Normalize(norm, sub);
            len = Vu0_vector_length(sub) - DAT_00459430[count1];
            if (count1 == 2 && pParent != 0) {
                sceVu0ScaleVector(sub, norm, len);
                sceVu0SubVector(pos_now[count1], pos_now[count1], sub);
            } else {
                sceVu0ScaleVector(sub, norm, len * (0.2f + 0.04f * count1));
                sceVu0AddVector(pos_now[count1 - 1], pos_now[count1 - 1], sub);
                sceVu0ScaleVector(sub, norm, len * (1.0f - (0.2f + 0.04f * count1)));
                sceVu0SubVector(pos_now[count1], pos_now[count1], sub);
            }
            if (pWep->mParent_jnt_status != 2 || (pParent->mCondition & 0x40000000) || (pParent->mCondition & 0x2000000000000)) {
                if (count1 == 11 && pParent == 0) {
                    if (Adj_scr_line_check(DAT_004bd960, 5, pos_now[11], pos_old[11], 0, norm)) {
                        Vu0CopyVectorMove(norm2, norm);
                        scr_adj_flag = 1;
                    }
                }
            }
            pWep->mAdj_flag &= ~1;
            pWf->pCtrl->mAdj_flag &= ~1;
            if (count0 == 0 && count1 == 11 && pWep->mParent_jnt_status == 2 && pWep->mParent_wep_no == 2) {
                Vu0CopyVectorMove(pWf->pCtrl->mRoot_mat[3], pParent->mPos);
                pWf->pCtrl->mRot[1] = pParent->mRot[1];
                Vu0_make_matrix_XYZ_ntrans(pWf->pCtrl->mRoot_mat, pWf->pCtrl->mRot);
                Vu0CopyVectorMove(pWf->pCtrl->mRoot_mat[3], pParent->mPos);
                pParent->mAdj_flag |= 1;
                if (Obj_adjust((classADJ_OBJ *)&pWep->mAdj, 0)) {
                    pos_now[count1][0] -= 0.5f * (pos_now[count1][0] - pWep->mpAdj_result->mPos[0]);
                    pos_now[count1][2] -= 0.5f * (pos_now[count1][2] - pWep->mpAdj_result->mPos[2]);
                }
                pParent->mAdj_flag &= ~1;
            }
            pWep->mAdj_flag |= 1;
            pWf->pCtrl->mAdj_flag |= 1;
            if (floor_y0[count1] != -3.4028235e38f) {
                if (pos_now[count1][1] < floor_y0[count1] + DAT_00459400[count1]) {
                    if (pWf->spd[count1][1] > -11.2f) {
                        pos_now[count1][1] = floor_y0[count1] + DAT_00459400[count1];
                    } else {
                        pos_now[count1][1] = -0.8f * pWf->spd[count1][1] + (floor_y0[count1] + DAT_00459400[count1]);
                    }
                }
            }
        }
    }
    for (count0 = 2; count0 < 12; count0++) {
        pWf->ground_flag[count0] = 1;
        if (floor_y0[count0] != -3.4028235e38f) {
            if (pos_now[count0][1] - floor_y0[count0] > 3.0f + DAT_00459400[count0]) {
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
            if (count0 == 11 && pParent != 0 && (pParent->mCondition & 0x40000000) && !pWf->ground_flag_old[count0]) {
                Set_chain_efc(pos_now[count0]);
                se_call_setid_com(0x5050600, pWep, pWep->mGroup, pWep->mId, pWep->mRoot_mat[3], 0, 0, 0);
            }
        } else {
            sceVu0SubVector(sub, pos_now[count0], pos_old[count0]);
            sceVu0ScaleVector(pWf->spd[count0], sub, 0.9f);
            pWf->spd[count0][3] = 0.0f;
        }
    }
    if (scr_adj_flag && !pWf->ground_flag[11]) {
        len = Vu0_vector_length(pWf->spd[11]);
        dir_y0 = (int)(651.8986f * FUN_0011f840(norm2[0], norm2[2])) & 0xfff;
        dir_y1 = (int)(651.8986f * FUN_0011f840(pWf->spd[11][0], pWf->spd[11][2])) & 0xfff;
        if (ABS(dir_y2 = Dir_value_get(dir_y0 - dir_y1)) > 1024) {
            dir_y1 = (dir_y0 + dir_y2 + 2048) & 0xfff;
            pWf->spd[11][0] = len * SIN(dir_y1);
            pWf->spd[11][2] = len * COS(dir_y1);
            if (len > 20.0f) {
                scr_hit_se_set(pWep, 0);
            }
        }
    }
    for (count0 = 2; count0 < 12; count0++) {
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
    if (pWep->mParent_jnt_status == 6 && pWep->mWep_throw_group != 15) {
        pHit_wk = get_hit_work_adr(HIT(pWep), 0);
        if (pHit_wk && pHit_wk->mFlag && (pHit_wk->mAttr & 0x8000000000000000ULL)) {
            pWep->mWep_hit_cancel_flag = 30;
        }
    }
    all_param_clear(HIT(pWep));
    if (pWep->mParent_jnt_status == 6 && pWep->mWep_throw_group != 15) {
        hit_work_set(HIT(pWep), 0, pWep->mWep_throw_group, pWep->mOwner_id, &pos_now[1], &pos_now[11], &pos_old[1], &pos_old[11],
                     40.0f, 40.0f, 3, 3.0f);
    } else {
        hit_work_set(HIT(pWep), 0, 7, (int)pParent, &pos_now[11], &pos_now[11], &pos_old[11], &pos_old[11],
                     70.0f, 70.0f, 1, 3.0f);
    }
    hit_work_set(HIT(pWep), 1, 4, pWep->mOwner_id, &pos_now[11], &pos_now[11], &pos_old[11], &pos_old[11],
                 40.0f, 40.0f, 1, 1.0f);
    if (Vu0_vector_length(pWf->spd[11]) > 10.0f) {
        if (pWep->mParent_jnt_status == 2 && (seq_get(pParent->mpMotion, 0) & 0x80000000)) {
            get_hit_work_adr(HIT(pWep), 0)->mFlag = 1;
            get_hit_work_adr(HIT(pWep), 1)->mFlag = 0;
        } else if (pWep->mParent_jnt_status == 6 && pWep->mWep_throw_group != 15) {
            if (pWep->mWep_hit_cancel_flag) {
                if (pWep->mWep_hit_cancel_flag > 0) {
                    pWep->mWep_hit_cancel_flag--;
                }
                get_hit_work_adr(HIT(pWep), 0)->mFlag = 0;
            } else {
                get_hit_work_adr(HIT(pWep), 0)->mFlag = 1;
            }
            get_hit_work_adr(HIT(pWep), 1)->mFlag = 0;
        } else {
            get_hit_work_adr(HIT(pWep), 0)->mFlag = 0;
            if (pWep->mFree3) {
                get_hit_work_adr(HIT(pWep), 1)->mFlag = 0;
            } else {
                get_hit_work_adr(HIT(pWep), 1)->mFlag = 1;
            }
        }
    } else {
        get_hit_work_adr(HIT(pWep), 0)->mFlag = 0;
        if (pWep->mFree3) {
            get_hit_work_adr(HIT(pWep), 1)->mFlag = 0;
        } else {
            get_hit_work_adr(HIT(pWep), 1)->mFlag = 1;
        }
    }
    hit_entry(&DAT_004b1c08, HIT(pWep));
    pWep->mWep_hit_set_flag = 0;
    if (pWep->mId == 216) {
        sceVu0CopyVector(pl_pos, DAT_00507e20);
        pl_pos[3] = 1.0f;
        distance = Fpu_distance(pl_pos, pWep->mpWmat[8][3]);
        if (distance < 1500.0f) {
            if (pWep->mSecall_timer) {
                se_call(0x1ed80600, pWep, pWep->mpWmat[8][3], 4, 0, 0);
                pWep->mSecall_timer--;
            } else {
                se_call(0x1ed80600, pWep, pWep->mpWmat[8][3], 0, 0, 0);
                pWep->mSecall_timer = 60;
            }
        } else {
            Se_kill(0x1ed80600, pWep);
            pWep->mSecall_timer = 0;
        }
    }
}

#endif
