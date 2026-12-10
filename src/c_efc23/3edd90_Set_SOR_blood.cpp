// Recovered from c_efc23.cpp: Set_SOR_blood at 0x3edd90, 3528 bytes.

// Set_SOR_blood  0x3edd90  (3528 bytes)  from c_efc23.cpp

#ifndef RECOVERED_SET_SOR_BLOOD_CPP
#define RECOVERED_SET_SOR_BLOOD_CPP

#include "include/vu0.h"

class classEFFECT;
class classHIT;
class classOBJ_MODEL;

class classMODEL {
public:
    unsigned char _pad_0[64];
    float mPos[4];                   // +0x40
    unsigned char _pad_50[0x90 - 0x50];
    sceVu0FMATRIX *mpWmat;           // +0x90
};

struct HIT_WORK {
    unsigned char _pad_0[129];
    unsigned char dir;               // +0x81
    unsigned char _pad_82[0x90 - 0x82];
    sceVu0FVECTOR pos;               // +0x90
};

class classCHARACTER {
public:
    unsigned char _pad_0[80];
    classMODEL mModel;               // +0x50
    unsigned char _pad_e4[0x430 - 0x50 - sizeof(classMODEL)];
    unsigned char mHit[0x458 - 0x430]; // +0x430
    unsigned long mCondition;        // +0x458
    unsigned long mCondition2;       // +0x460
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;            // +0x1
    unsigned char _pad_2[78];
    classMODEL mModel;               // +0x50
    unsigned char _pad_e4[0x384 - 0x50 - sizeof(classMODEL)];
    classWEAPON *pOya;               // +0x384
};

struct DIR_TBL {
    short x;
    short y;
};

extern unsigned char DAT_00551403;
extern unsigned int DAT_004ec270;
extern DIR_TBL DAT_00493c80[];
extern unsigned int DAT_00493ca8[];
extern unsigned int DAT_00493cb8[];
extern unsigned int DAT_00493cc8[];
extern unsigned int DAT_00493cd8[];
extern unsigned int DAT_00493ce8[];
extern float DAT_00493d00[];
extern float DAT_00493d0c[];
extern float DAT_00493d18[];
extern float DAT_00493d24[];

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)
#define SPR_MAT ((float (*)[4])0x70000200)

extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" classEFFECT *Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" short Dir_get(float, float, float, float);
extern "C" void Vu0_make_matrix_YXZ(void *, short *);
extern "C" classEFFECT *Set_splash(float *, float *, float, unsigned short, unsigned char);
extern "C" classEFFECT *Set_all_tbl_efc_dir(unsigned short, unsigned int, float *, unsigned short, unsigned short);
extern "C" classEFFECT *Set_all_tbl_efc_obj(unsigned short, classOBJ_MODEL *, float *, unsigned char, unsigned char, unsigned int);

unsigned int Set_SOR_blood(classCHARACTER *pChar, classWEAPON *pWep, unsigned int flag, float *set_pos, unsigned short dir_y)
{
    classMODEL *pMod;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR spd;
    sceVu0FVECTOR spd2;
    float ratio;
    HIT_WORK *pHit;
    unsigned int i;
    short spd_dir[3];
    short dir_x;
    unsigned char size;
    unsigned char dir;
    unsigned char jnt;
    unsigned char kind;
    unsigned char hit_id;
    classMODEL *pOya_model;

    jnt = 0xff;
    if (DAT_00551403 & 1) return 0;
    if (!pChar) return 0;
    pMod = &pChar->mModel;
    hit_id = (flag >> 16) & 0xf;
    if (flag & 8) {
        size = flag & 7;
    } else if (pChar->mCondition2 & 0x4000000000) {
        size = 2;
    } else if (pChar->mCondition2 & 0x2000000000) {
        size = 1;
    } else {
        size = 0;
    }
    if (flag & 0x10) {
        pHit = 0;
    } else {
        pHit = get_hit_work_adr((classHIT *)pChar->mHit, hit_id);
    }
    if (flag & 0x40) jnt = (flag >> 9) & 0x3f;
    if (flag & 0x10) {
        kind = (flag >> 20) & 0xf;
    } else if (pChar->mCondition & 0x80) {
        kind = 3;
    } else if (pChar->mCondition & 0x2000000) {
        kind = 1;
    } else if (pChar->mCondition & 0x4000000) {
        kind = 2;
    } else {
        kind = 0;
    }
    if (pChar->mCondition2 & 1) {
        Set_all_tbl_efc_pos(84, 0x4000, pChar->mModel.mPos);
        size = 2;
    }
    if (pWep && dir_y == 0xffff) {
        if (pWep->mGroup == 4) {
            if (pWep->pOya) {
                pOya_model = &pWep->pOya->mModel;
            } else {
                pOya_model = &pWep->mModel;
            }
        } else {
            pOya_model = &pWep->mModel;
        }
        dir_y = Dir_get(pMod->mPos[0], pMod->mPos[2], pOya_model->mPos[0], pOya_model->mPos[2]);
    }
    if (!set_pos) {
        if (jnt != 0xff) {
            sceVu0CopyVector(pos, pChar->mModel.mpWmat[jnt][3]);
        } else {
            sceVu0CopyVector(pos, get_hit_work_adr((classHIT *)pChar->mHit, (flag >> 16) & 0xf)->pos);
            ratio = 1.0f / pos[3];
            pos[0] *= ratio;
            pos[1] *= ratio;
            pos[2] *= ratio;
            pos[3] = 1.0f;
        }
    } else {
        sceVu0CopyVector(pos, set_pos);
        pos[3] = 1.0f;
    }

    switch (kind) {
    case 0:
        Set_all_tbl_efc_pos(DAT_00493cb8[size], 0x4000, pos);
        spd[0] = 0.0f;
        spd[1] = 0.0f;
        spd[2] = DAT_00493d00[size];
        spd[3] = 0.0f;
        i = size * 2 + 2;
        while (i--) {
            spd_dir[2] = 0;
            spd_dir[0] = (RAND() & 0x7ff) + 2048;
            spd_dir[1] = dir_y + (RAND() & 0x7ff) - 1023;
            Vu0_make_matrix_YXZ(SPR_MAT, spd_dir);
            sceVu0ApplyMatrix(spd2, SPR_MAT, spd);
            Set_splash(pos, spd2, -0.8f, (RAND() & 0x7f) + 192, 0);
        }
        break;
    case 1:
        Set_all_tbl_efc_pos(DAT_00493ca8[size], 0x4000, pos);
        dir = get_hit_work_adr((classHIT *)pChar->mHit, hit_id)->dir;
        dir_x = DAT_00493c80[dir].x;
        dir_y += DAT_00493c80[dir].y;
        Set_all_tbl_efc_dir(DAT_00493cd8[size], 0x4000, pos, dir_x + (RAND() & 0x1f), dir_y + (RAND() & 0x1f));
        spd[0] = 0.0f;
        spd[1] = 0.0f;
        spd[2] = DAT_00493d0c[size];
        spd[3] = 0.0f;
        i = size + 2;
        while (i--) {
            spd_dir[2] = 0;
            spd_dir[0] = dir_x + (RAND() & 0xff) - 127;
            spd_dir[1] = dir_y + (RAND() & 0xff) - 127;
            Vu0_make_matrix_YXZ(SPR_MAT, spd_dir);
            sceVu0ApplyMatrix(spd2, SPR_MAT, spd);
            Set_splash(pos, spd2, -0.2f, (RAND() & 0x7f) + 384, 0);
        }
        break;
    case 2:
        Set_all_tbl_efc_dir(DAT_00493cc8[size], 0x4000, pos, 0, dir_y);
        spd[0] = 0.0f;
        spd[1] = 0.0f;
        spd[2] = DAT_00493d18[size];
        spd[3] = 0.0f;
        i = size + 2;
        while (i--) {
            spd_dir[2] = 0;
            spd_dir[0] = (RAND() & 0x3ff) - 511;
            spd_dir[1] = dir_y + (RAND() & 0x3ff) - 511;
            Vu0_make_matrix_YXZ(SPR_MAT, spd_dir);
            sceVu0ApplyMatrix(spd2, SPR_MAT, spd);
            Set_splash(pos, spd2, -0.2f, (RAND() & 0x7f) + 320, 0);
        }
        break;
    case 3:
        Set_all_tbl_efc_pos(DAT_00493ce8[size], 0x4000, pos);
        spd[0] = 0.0f;
        spd[1] = 0.0f;
        spd[2] = DAT_00493d24[size];
        spd[3] = 0.0f;
        i = size * 2 + 2;
        while (i--) {
            spd_dir[2] = 0;
            spd_dir[0] = (RAND() & 0x3ff) + 2048;
            spd_dir[1] = RAND() & 0xfff;
            Vu0_make_matrix_YXZ(SPR_MAT, spd_dir);
            sceVu0ApplyMatrix(spd2, SPR_MAT, spd);
            Set_splash(pos, spd2, -0.8f, (RAND() & 0x7f) + 384, 0);
        }
        break;
    case 4:
        Set_all_tbl_efc_obj(DAT_00493cc8[size], (classOBJ_MODEL *)pChar, set_pos, jnt, 9, 0x4000);
        spd[0] = 0.0f;
        spd[1] = 0.0f;
        spd[2] = DAT_00493d18[size];
        spd[3] = 0.0f;
        i = size + 2;
        while (i--) {
            spd_dir[2] = 0;
            spd_dir[0] = (RAND() & 0x3ff) - 511;
            spd_dir[1] = dir_y + (RAND() & 0x3ff) - 511;
            Vu0_make_matrix_YXZ(SPR_MAT, spd_dir);
            sceVu0ApplyMatrix(spd2, SPR_MAT, spd);
            Set_splash(pos, spd2, -0.2f, (RAND() & 0x7f) + 320, 0);
        }
        break;
    case 5:
        Set_all_tbl_efc_obj(DAT_00493cb8[size], (classOBJ_MODEL *)pChar, set_pos, jnt, 9, 0x4000);
        spd[0] = 0.0f;
        spd[1] = 0.0f;
        spd[2] = DAT_00493d18[size];
        spd[3] = 0.0f;
        i = size + 2;
        while (i--) {
            spd_dir[2] = 0;
            spd_dir[0] = (RAND() & 0x3ff) - 511;
            spd_dir[1] = dir_y + (RAND() & 0x3ff) - 511;
            Vu0_make_matrix_YXZ(SPR_MAT, spd_dir);
            sceVu0ApplyMatrix(spd2, SPR_MAT, spd);
            Set_splash(pos, spd2, -0.2f, (RAND() & 0x7f) + 320, 0);
        }
        break;
    case 6:
        if (jnt == 0xff) {
            Set_all_tbl_efc_pos(34, 0x4000, pos);
        } else {
            Set_all_tbl_efc_obj(34, (classOBJ_MODEL *)pChar, 0, jnt, 9, 0x4000);
        }
        spd[0] = 0.0f;
        spd[1] = 0.0f;
        spd[2] = DAT_00493d00[size];
        spd[3] = 0.0f;
        i = size * 2 + 2;
        while (i--) {
            spd_dir[2] = 0;
            spd_dir[0] = (RAND() & 0x7ff) + 2048;
            spd_dir[1] = dir_y + (RAND() & 0x7ff) - 1023;
            Vu0_make_matrix_YXZ(SPR_MAT, spd_dir);
            sceVu0ApplyMatrix(spd2, SPR_MAT, spd);
            Set_splash(pos, spd2, -0.8f, (RAND() & 0x7f) + 192, 0);
        }
        break;
    }
    return 1;
}

#endif
