// Recovered from obstruct.cpp: Obstruct_floor_check at 0x276860, 448 bytes.
// Obstruct_floor_check

#ifndef RECOVERED_OBSTRUCT_FLOOR_CHECK_CPP
#define RECOVERED_OBSTRUCT_FLOOR_CHECK_CPP

// Recovered from adj_scr.cpp: Obstruct_floor_check at 0x276860, 448 bytes.
// Finds the floor under a character among the scenery and the obstructing
// objects. It starts from the scenery floor (if any) and then, for every
// active collision form, places the form's point on the character and
// checks it against each object's floor, keeping the highest one found.
// The floor normal reported for an object floor is the scenery's normal or
// straight up. On a hit it writes the height (when asked) and the normal,
// and returns 1; otherwise 0.

#include "include/vu0.h"

class classADJ_SCR;
class classADJ_SCR_CYLINDER;
class classWORK_CORE;

struct ADJ_SCR_FORM_WORK {
    signed char mFlag;             // +0x00
    unsigned char _pad_1[0x10 - 1];
    float mRadius;                 // +0x10
    float mHeight;                 // +0x14
    unsigned char _pad_18[0x40 - 0x18];
    sceVu0FVECTOR mOfs;            // +0x40
};                                 // 0x50 bytes

struct ADJ_OBJ_WORK {
    unsigned char _pad_0[0xa0];
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x281];
    signed char mAdj_obj_num;      // +0x281
    unsigned char _pad_282[2];
    ADJ_OBJ_WORK * mpAdj_obj;      // +0x284
    unsigned char _pad_288[0x3b0 - 0x288];
    unsigned char mAdj_scr[8];     // +0x3b0
    float * mpPos;                 // +0x3b8
    unsigned char _pad_3bc[0x3c8 - 0x3bc];
    int mForm_num;                 // +0x3c8
    ADJ_SCR_FORM_WORK * mpForm;    // +0x3cc
    float mScale;                  // +0x3d0
};

extern "C" int floor_check(classADJ_SCR_CYLINDER *, float *, float *);
extern "C" void offset_calc(classADJ_SCR *, float *, float *);
extern "C" int Obj_floor_check(classWORK_CORE *, float *, float *, float);

int Obstruct_floor_check(classCHARACTER * pChar, float * pHeight, float * floor_norm)
{
    float hh;
    float hh2;
    int work_loop;
    int work_loop2;
    int flag;
    sceVu0FVECTOR norm;
    sceVu0FVECTOR norm2;
    sceVu0FVECTOR vec;
    ADJ_SCR_FORM_WORK * pForm;
    ADJ_OBJ_WORK * pAdj_wk;

    hh = -3.4028235e38f;
    flag = floor_check((classADJ_SCR_CYLINDER *)pChar->mAdj_scr, &hh2, norm2);
    if (flag) {
        hh = hh2;
        sceVu0CopyVector(norm, norm2);
    }
    norm2[0] = 0.0f;
    norm2[2] = 0.0f;
    norm2[1] = 1.0f;
    norm2[3] = 0.0f;
    pForm = pChar->mpForm;
    for (work_loop = 0; work_loop < pChar->mForm_num; work_loop++, pForm++) {
        if (pForm->mFlag) {
            offset_calc((classADJ_SCR *)pChar->mAdj_scr, vec, pForm->mOfs);
            sceVu0AddVector(vec, pChar->mpPos, vec);
            vec[1] += pForm->mHeight;
            pAdj_wk = pChar->mpAdj_obj;
            for (work_loop2 = 0; work_loop2 < pChar->mAdj_obj_num; work_loop2++, pAdj_wk++) {
                if (Obj_floor_check((classWORK_CORE *)pChar, &hh2, vec, pForm->mRadius * pChar->mScale)) {
                    if (hh2 > hh) {
                        hh = hh2;
                        Vu0CopyVectorMove(norm, norm2);
                    }
                    flag = 1;
                }
            }
        }
    }
    if (flag) {
        if (pHeight) {
            *pHeight = hh;
        }
        sceVu0CopyVector(floor_norm, norm);
    }
    return flag;
}

#endif
