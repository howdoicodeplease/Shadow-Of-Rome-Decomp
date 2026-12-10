// Recovered from c_adj_scr_man.cpp: Cube_exclude_char_check at 0x144460, 732 bytes.
// push characters out of a cube

// Recovered from c_adj_scr_man.cpp: Cube_exclude_char_check at 0x144460,
// 732 bytes. Pushes every live character (both work lists) that is inside
// the cube mat (half sizes rad0/rad1 on either side) out through the face
// given by dir: axis dir / 2, towards rad0 for odd dir (minus the
// character's radius) or rad1 for even dir (plus it). The new position is
// written to the character's adjust target and flagged. Returns how many
// characters were moved.

#ifndef RECOVERED_CUBE_EXCLUDE_CHAR_CHECK_CPP
#define RECOVERED_CUBE_EXCLUDE_CHAR_CHECK_CPP

#include "include/vu0.h"

class classADJ_SCR {
public:
    float rad_get(int no);
};

class classCHARACTER {
public:
    unsigned char mBe_flag;         // +0x00
    unsigned char _pad_1[0x3b0 - 0x1];
    classADJ_SCR mAdj_scr;          // +0x3b0
    unsigned char _pad_3b1[0x67d - 0x3b1];
    signed char mExclude_flag;      // +0x67d
    unsigned char _pad_67e[0x680 - 0x67e];
    sceVu0FVECTOR mExclude_pos;     // +0x680
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *pNext;
    classCHARACTER *pWork;
};

// The unit x, y and z axes.
struct AXIS_TBL {
    sceVu0FVECTOR v[3];
};
extern AXIS_TBL DAT_00428e40;

extern WORK_MAN_LIST *DAT_004e69e8;
extern WORK_MAN_LIST *DAT_004e69e4;

extern int cube_inner_check(classCHARACTER *pChar, sceVu0FMATRIX mat, float *rad0, float *rad1);
extern "C" void sceVu0ScaleVector(float *v0, float *v1, float s);
extern "C" void sceVu0MulVector(float *v0, float *v1, float *v2);
extern "C" void sceVu0SubVector(float *v0, float *v1, float *v2);
extern "C" void sceVu0AddVector(float *v0, float *v1, float *v2);
extern "C" void sceVu0ApplyMatrix(float *v0, sceVu0FMATRIX m, float *v1);

int Cube_exclude_char_check(sceVu0FMATRIX mat, float *rad0, float *rad1, int dir)
{
    WORK_MAN_LIST *pList;
    classCHARACTER *pChar;
    int num = 0;

    pList = DAT_004e69e8;
    while (pList) {
        pChar = pList->pWork;
        pList = pList->pNext;
        if (pChar->mBe_flag & 8) {
            continue;
        }
        if (cube_inner_check(pChar, mat, rad0, rad1)) {
            AXIS_TBL axis = DAT_00428e40;
            sceVu0FVECTOR v;
            sceVu0FVECTOR s;
            sceVu0CopyVector(v, axis.v[dir / 2]);
            sceVu0ScaleVector(s, axis.v[dir / 2], pChar->mAdj_scr.rad_get(0));
            if (dir & 1) {
                sceVu0MulVector(v, rad0, v);
                sceVu0SubVector(v, v, s);
            } else {
                sceVu0MulVector(v, rad1, v);
                sceVu0AddVector(v, v, s);
            }
            v[3] = 1.0f;
            sceVu0ApplyMatrix(pChar->mExclude_pos, mat, v);
            pChar->mExclude_flag = 1;
            num++;
        }
    }
    pList = DAT_004e69e4;
    while (pList) {
        pChar = pList->pWork;
        pList = pList->pNext;
        if (pChar->mBe_flag & 8) {
            continue;
        }
        if (cube_inner_check(pChar, mat, rad0, rad1)) {
            AXIS_TBL axis = DAT_00428e40;
            sceVu0FVECTOR v;
            sceVu0FVECTOR s;
            Vu0CopyVectorMove(v, axis.v[dir / 2]);
            sceVu0ScaleVector(s, axis.v[dir / 2], pChar->mAdj_scr.rad_get(0));
            if (dir & 1) {
                sceVu0MulVector(v, rad0, v);
                sceVu0SubVector(v, v, s);
            } else {
                sceVu0MulVector(v, rad1, v);
                sceVu0AddVector(v, v, s);
            }
            v[3] = 1.0f;
            sceVu0ApplyMatrix(pChar->mExclude_pos, mat, v);
            pChar->mExclude_flag = 1;
            num++;
        }
    }
    return num;
}

#endif
