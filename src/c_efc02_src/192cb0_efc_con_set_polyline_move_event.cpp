// Recovered from c_efc02_src.cpp: efc_con_set_polyline_move_event at 0x192cb0, 616 bytes.
// efc_con_set_polyline_move family

#ifndef RECOVERED_EFC_CON_SET_POLYLINE_MOVE_EVENT_CPP
#define RECOVERED_EFC_CON_SET_POLYLINE_MOVE_EVENT_CPP

// Recovered from efc_con.cpp: classEFC_CON_SET_STAND::
// efc_con_set_polyline_move_event at 0x192cb0, 616 bytes. A polyline effect
// attached to an object. Each frame it moves the start position with the
// parent (and dies when the parent position cannot be found), recomputes the
// end offset from the set data, turns it with the parent (by its joint
// matrix, its own matrix, its direction or its yaw), and makes the
// polyline rebuild its vertices before the normal polyline update runs.

#include "include/vu0.h"

class classEFC_SET_STAND;
class classEFFECT;

struct EFC_SET_DATA_POLYLINE {
    unsigned char _pad_0[0x10];
    sceVu0FVECTOR pos;             // +0x10
    unsigned char _pad_20[0x60 - 0x20];
    sceVu0FVECTOR end;             // +0x60
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x48];
    short mDir[3];                 // +0x48
    unsigned char _pad_4e[0xb0 - 0x4e];
    short mAngle_x;                // +0xb0
    short mAngle_y;                // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpMtx)[4][4];          // +0xe0
};

class classEFC_CON_SET_STAND {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x2d - 0x12];
    unsigned char mRno1;           // +0x2d
    unsigned char _pad_2e[0x40 - 0x2e];
    classOBJ_MODEL * mpObj;        // +0x40
    unsigned char _pad_44[0x50 - 0x44];
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0x80 - 0x60];
    sceVu0FVECTOR mOfs;            // +0x80
    EFC_SET_DATA_POLYLINE * mpData; // +0x90
    unsigned char mJnt_no;         // +0x94
    unsigned char mParent_type;    // +0x95
    void efc_con_set_polyline_move_event(void);
};

// Sine table, 4096 entries for one turn.
extern float DAT_004232f0[4096];

extern "C" unsigned int calc_efc_con_set_pos(classEFFECT *, unsigned char, unsigned char, float *);
extern "C" void Vu0_make_matrix_YXZ(void *, short *);
extern "C" void efc_set_polyline_move_event(classEFC_SET_STAND *);

#define SPR_ROT   ((float (*)[4])0x70000200)
#define SPR_ANGLE ((short *)0x70000280)

void classEFC_CON_SET_STAND::efc_con_set_polyline_move_event(void)
{
    if (mpObj) {
        if (!calc_efc_con_set_pos((classEFFECT *)this, mJnt_no, mParent_type, mPos)) {
            mStatus |= 0x8000;
            return;
        }
        if (mpObj) {
            Vu0SubVector(mOfs, mpData->end, mpData->pos);
            if (((mParent_type >> 2) & 3) == 2) {
                switch (mParent_type & 3) {
                case 1:
                    sceVu0ApplyMatrix(mOfs, mpObj->mpMtx[mJnt_no], mOfs);
                    break;
                case 2:
                    sceVu0ApplyMatrix(mOfs, (float (*)[4])mpObj, mOfs);
                    break;
                case 3:
                    Vu0_make_matrix_YXZ(SPR_ROT, mpObj->mDir);
                    sceVu0ApplyMatrix(mOfs, SPR_ROT, mOfs);
                    break;
                }
            } else if (((mParent_type >> 2) & 3) == 3) {
                *(int *)SPR_ANGLE = 0;
                switch (mParent_type & 3) {
                case 1:
                    SPR_ANGLE[0] = mpObj->mAngle_x;
                    SPR_ANGLE[1] = mpObj->mAngle_y;
                    break;
                case 3:
                    SPR_ANGLE[0] = mpObj->mDir[0];
                    SPR_ANGLE[1] = mpObj->mDir[1];
                    break;
                }
                if (SPR_ANGLE[0]) {
                    SPR_ANGLE[2] = 0;
                    Vu0_make_matrix_YXZ(SPR_ROT, SPR_ANGLE);
                    sceVu0ApplyMatrix(mOfs, SPR_ROT, mOfs);
                } else if (SPR_ANGLE[1]) {
                    short a = SPR_ANGLE[1];
                    float s = DAT_004232f0[a & 0xfff];
                    float c = DAT_004232f0[(a + 0x400) & 0xfff];
                    float x = mOfs[0];
                    mOfs[0] = mOfs[2] * s + x * c;
                    mOfs[1] = mOfs[1];
                    mOfs[2] = mOfs[2] * c - x * s;
                }
            }
            mRno1 = 0;
        }
    }
    efc_set_polyline_move_event((classEFC_SET_STAND *)this);
}

#endif
