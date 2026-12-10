// Recovered from om_sub.cpp: Om_explode_init at 0x1d8df0, 1768 bytes.
// fable2 clean C

// Recovered from om_common.cpp: Om_explode_init at 0x1d8df0, 1768 bytes.
// Starts the explosion of a model: every joint gets its world position, a
// start speed (away from the centre and/or a random direction), gravity, the
// flag word and the floor height under it, then Om_explode_move runs once.

#ifndef RECOVERED_OM_EXPLODE_INIT_CPP
#define RECOVERED_OM_EXPLODE_INIT_CPP

#include "include/vu0.h"

class classADJ_SCR_LINE;

struct _JNT_WK {
    float mat[3][4];               // +0x00
    float pos[4];                  // +0x30
    unsigned char _pad_40[0xc0 - 0x40];
    short rot[4];                  // +0xc0
    unsigned char _pad_c8[0xe0 - 0xc8];
};

class classMODEL {
public:
    unsigned int mAttribute;       // +0x00
    unsigned char _pad_4[0x40 - 4];
    float mPos[4];                 // +0x40
    unsigned char _pad_50[0x60 - 0x50];
    short mDir[3];                 // +0x60
    unsigned char _pad_66[0x6a - 0x66];
    unsigned short mJnt_num;       // +0x6a
    unsigned char _pad_6c[0x80 - 0x6c];
    _JNT_WK *mpJnt;                // +0x80
};

extern classADJ_SCR_LINE DAT_004bd960;
extern unsigned int DAT_004ec270;

extern "C" void Vu0_make_matrix_ZYX(void *, short *);
extern "C" void Vu0_make_matrix_XYZ(void *, short *);
extern "C" int floor_check_pos(classADJ_SCR_LINE *, float *, float *);
int Om_explode_move(classMODEL *, float *, unsigned int, unsigned int);

#define RAND() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

#define WK_FLAG (*(unsigned int *)&pfData[4])
#define ROT_TYPE_SET(n) { unsigned int f; f = WK_FLAG; f &= 0xfffcfff7; f |= ((n) << 16) | 8; pfData[4] = *(float *)&f; }

#define Fabs(x) ((x) < 0.0f ? -(x) : (x))

int Om_explode_init(classMODEL *pMod, float *pfWork, unsigned int jnt_stt, unsigned int jnt_num, short dir, short dir_w, float spd0, float gravity, unsigned int flag)
{
    sceVu0FVECTOR unit_vec = {0.0f, 1.0f, 0.0f, 1.0f};
    sceVu0FVECTOR tmp_vec;
    sceVu0FVECTOR spd_vec;
    sceVu0FMATRIX tmp_mat;
    sceVu0FVECTOR pos;
    _JNT_WK *pJnt;
    float *pfData;
    float height;
    int i;
    short exp_dir[3];

    pfData = pfWork;
    if (pMod == 0) {
        return 0;
    }
    pMod->mAttribute |= 0x20;
    if (jnt_stt >= pMod->mJnt_num) {
        jnt_stt = pMod->mJnt_num;
    }
    if (jnt_stt + jnt_num > pMod->mJnt_num) {
        jnt_num = pMod->mJnt_num - jnt_stt;
    }
    pJnt = &pMod->mpJnt[jnt_stt];
    for (i = 0; i < jnt_num; pfData += 8, pJnt++, i++) {
        pJnt->rot[0] = pMod->mDir[0];
        pJnt->rot[1] = pMod->mDir[1];
        pJnt->rot[2] = pMod->mDir[2];
        exp_dir[0] = pMod->mDir[0];
        exp_dir[1] = pMod->mDir[1];
        exp_dir[2] = pMod->mDir[2];
        pos[0] = pJnt->pos[0];
        pos[1] = pJnt->pos[1];
        pos[2] = pJnt->pos[2];
        Vu0_make_matrix_ZYX(pJnt, pJnt->rot);
        pJnt->pos[0] = pos[0];
        pJnt->pos[1] = pos[1];
        pJnt->pos[2] = pos[2];
        pJnt->pos[0] = pos[0];
        pJnt->pos[1] = pos[1];
        pJnt->pos[2] = pos[2];
        Vu0_make_matrix_XYZ(tmp_mat, exp_dir);
        tmp_vec[0] = pJnt->pos[0];
        tmp_vec[1] = pJnt->pos[1];
        tmp_vec[2] = pJnt->pos[2];
        tmp_vec[3] = pJnt->pos[3];
        sceVu0ApplyMatrix(tmp_vec, tmp_mat, pJnt->pos);
        Vu0CopyVector(spd_vec, tmp_vec);
        Vu0CopyVectorMoveW(pJnt->pos, tmp_vec);
        pfData[3] = gravity;
        pfData[4] = *(float *)&flag;
        if (flag & 0x30000)
        switch ((flag & 0x30000) >> 16) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            WK_FLAG &= 0xfffcffff;
            if (Fabs(tmp_vec[0]) < Fabs(tmp_vec[1] / 2.0f) && Fabs(tmp_vec[2]) < Fabs(tmp_vec[1] / 2.0f)) {
                ROT_TYPE_SET(1)
            } else if (Fabs(tmp_vec[0]) < Fabs(tmp_vec[2])) {
                ROT_TYPE_SET(0)
            } else {
                ROT_TYPE_SET(2)
            }
            break;
        }
        if (!(flag & 0x300)) {
            pJnt->pos[0] += pMod->mPos[0];
            pJnt->pos[1] += pMod->mPos[1];
            pJnt->pos[2] += pMod->mPos[2];
        }
        tmp_vec[0] += pMod->mPos[0];
        tmp_vec[1] += pMod->mPos[1];
        tmp_vec[2] += pMod->mPos[2];
        if (flag & 0x10) {
            sceVu0Normalize(spd_vec, spd_vec);
            sceVu0ScaleVector(spd_vec, spd_vec, spd0);
            pfData[0] = spd_vec[0];
            pfData[1] = spd_vec[1];
            pfData[2] = spd_vec[2];
        }
        if (flag & 0x20) {
            exp_dir[0] = RAND() & 0x3ff;
            exp_dir[1] = (unsigned int)(dir + dir_w * (RAND() & 0xfff)) >> 12;
            exp_dir[2] = 0;
            Vu0_make_matrix_XYZ(tmp_mat, exp_dir);
            sceVu0ApplyMatrix(spd_vec, tmp_mat, unit_vec);
            sceVu0ScaleVector(spd_vec, spd_vec, spd0);
            pfData[0] += spd_vec[0];
            pfData[1] += spd_vec[1];
            pfData[2] += spd_vec[2];
        }
        if (flag & 1) {
            tmp_vec[1] += 50.0f;
            floor_check_pos(&DAT_004bd960, tmp_vec, &height);
            tmp_vec[1] -= 50.0f;
            if (flag & 0x400) {
                if (height > pMod->mPos[1]) {
                    height = pMod->mPos[1];
                }
            }
            if (height > 10.0f + tmp_vec[1]) {
                height = tmp_vec[1] - 200.0f;
            }
        } else {
            height = tmp_vec[1] - 150.0f;
        }
        if (flag & 0x300) {
            pfData[5] = height - tmp_vec[1];
        } else {
            pfData[5] = height;
        }
    }
    if (flag & 0x300) {
        pMod->mDir[0] = 0;
        pMod->mDir[1] = 0;
        pMod->mDir[2] = 0;
    }
    Om_explode_move(pMod, pfWork, jnt_stt, jnt_num);
    return 1;
}

#endif
