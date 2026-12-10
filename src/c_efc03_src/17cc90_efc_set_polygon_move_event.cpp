// Recovered from c_efc03_src.cpp: efc_set_polygon_move_event at 0x17cc90, 1440 bytes.
// efc_set_polygon_move family

#ifndef RECOVERED_EFC_SET_POLYGON_MOVE_EVENT_CPP
#define RECOVERED_EFC_SET_POLYGON_MOVE_EVENT_CPP

// Recovered from efc_set_polygon.cpp: classEFC_SET_POLYGON::
// efc_set_polygon_move_event at 0x17cc90, 1440 bytes. Per-frame update of a
// polygon effect. The first frame allocates its four corner vertices; the
// next builds them from the set size (rotated by the effect direction and,
// depending on the parent mode, by the parent's matrix or direction) around
// the position. Every frame it then decides whether the effect is shown,
// steps the colour animation and the alpha fade (a sine wave or a random
// flicker).

#include "include/vu0.h"

class classHEAP;

struct EFC_SET_DATA_POLYGON {
    unsigned char _pad_0[0xb];
    unsigned char alpha;           // +0x0b
    unsigned char _pad_c;
    unsigned char disp_mode;       // +0x0d
    unsigned char _pad_e;
    unsigned char disp_mask;       // +0x0f
    unsigned char _pad_10[0x40 - 0x10];
    float w0;                      // +0x40
    float w1;                      // +0x44
    float h0;                      // +0x48
    float h1;                      // +0x4c
    unsigned char _pad_50[2];
    unsigned short fade_spd;       // +0x52
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x48];
    short mDir[3];                 // +0x48
    unsigned char _pad_4e[0xe0 - 0x4e];
    float (*mpMtx)[4][4];          // +0xe0
};

class classEFC_SET_POLYGON {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x20 - 0x12];
    unsigned int mRgba;            // +0x20
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mRno0;           // +0x2c
    unsigned char mRno1;           // +0x2d
    unsigned char _pad_2e[0x38 - 0x2e];
    sceVu0FVECTOR * mpVertex;      // +0x38
    unsigned char _pad_3c[4];
    classOBJ_MODEL * mpObj;        // +0x40
    unsigned char _pad_44[4];
    short mDir[3];                 // +0x48
    unsigned char _pad_4e[2];
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0x90 - 0x60];
    EFC_SET_DATA_POLYGON * mpData; // +0x90
    unsigned char mJnt_no;         // +0x94
    unsigned char mParent_type;    // +0x95
    unsigned char _pad_96[0xa0 - 0x96];
    unsigned char mCol_flag;       // +0xa0
    unsigned char mCol_add;        // +0xa1
    signed char mCol_wait;         // +0xa2
    unsigned char mCol_no;         // +0xa3
    unsigned int * mpCol_tbl;      // +0xa4
    unsigned char mFade_flag;      // +0xa8
    unsigned char mFade_type;      // +0xa9
    unsigned short mFade_angle;           // +0xaa
    float mFade_width;             // +0xac
    void efc_set_polygon_move_event(void);
};

extern classHEAP DAT_004bd6c0;
// Sine table, 4096 entries for one turn.
extern float DAT_004232f0[4096];
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004e74a5;

extern "C" unsigned int * malloc(classHEAP *, unsigned int, int);
extern "C" void Vu0_make_matrix_YXZ(void *, short *);

// Pseudo-random seed of the event effects, stepped in place as one assignment expression.
extern unsigned int DAT_004ec274;
#define RAND_STEP() (DAT_004ec274 = \
    ((DAT_004ec274 << 1) + (DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5u)

// Scratchpad work area.
struct EFC_SPR_WORK {
    sceVu0FVECTOR vtx[32];         // 0x70000000
    sceVu0FMATRIX rot;             // 0x70000200
    sceVu0FMATRIX mat;             // 0x70000240
};

#define SPR ((EFC_SPR_WORK *)0x70000000)

inline int disp_check(unsigned char mode, unsigned char mask)
{
    if (mode) {
        if (DAT_004ea16c & 0x40000000) {
            if (mode & 2) {
                return 0;
            }
        } else {
            if (mode & 1) {
                return 0;
            }
        }
    }
    if (mask) {
        if (!(unsigned char)~(mask | DAT_004e74a5)) {
            return 0;
        }
    }
    return 1;
}

void classEFC_SET_POLYGON::efc_set_polygon_move_event(void)
{
    sceVu0FVECTOR * pFv;
    float dw0;
    float dw1;
    float dh0;
    float dh1;
    unsigned int ctr;

    if (mRno0 == 0) {
        if (!(mpVertex = (sceVu0FVECTOR *)malloc(&DAT_004bd6c0, 64, 16))) {
            mStatus |= 0x8000;
            return;
        }
        mRno0 = 1;
    }
    if (mRno1 == 0) {
        dw0 = 0.5f * mpData->w0;
        dw1 = 0.5f * mpData->w1;
        dh0 = 0.5f * mpData->h0;
        dh1 = 0.5f * mpData->h1;
        Vu0SetVectorXYZ1(SPR->vtx[0], -dw0, dh0, 0.0f);
        Vu0SetVectorXYZ1(SPR->vtx[1], dw0, dh1, 0.0f);
        Vu0SetVectorXYZ1(SPR->vtx[2], -dw1, -dh0, 0.0f);
        Vu0SetVectorXYZ1(SPR->vtx[3], dw1, -dh1, 0.0f);
        SPR->vtx[0][3] = SPR->vtx[1][3] = SPR->vtx[2][3] = SPR->vtx[3][3] = 0.0f;
        Vu0_make_matrix_YXZ(SPR->rot, mDir);
        if (mpObj && ((mParent_type >> 2) & 3) == 2) {
            switch (mParent_type & 3) {
            case 1:
                sceVu0MulMatrix(SPR->rot, mpObj->mpMtx[mJnt_no], SPR->rot);
                break;
            case 2:
                sceVu0MulMatrix(SPR->rot, (float (*)[4])mpObj, SPR->rot);
                break;
            case 3:
                Vu0_make_matrix_YXZ(SPR->mat, mpObj->mDir);
                sceVu0MulMatrix(SPR->rot, SPR->mat, SPR->rot);
                break;
            }
        }
        pFv = mpVertex;
        for (ctr = 0; ctr < 4; ctr++) {
            sceVu0ApplyMatrix((float *)(0x70000000 + ctr * 16), SPR->rot, (float *)(0x70000000 + ctr * 16));
            Vu0AddVector(pFv[ctr], mPos, (float *)(0x70000000 + ctr * 16));
        }
        mRno1 = 1;
    }
    if (disp_check(mpData->disp_mode, mpData->disp_mask)) {
        mStatus |= 1;
    } else {
        mStatus &= 0xfffe;
    }
    if ((mCol_flag & 0x40) ? 1 : 0) {
        if (--mCol_wait <= 0) {
            unsigned int no = mCol_no + mCol_add;
            int temp = 0xff >> ((mCol_flag & 0x30) >> 4);
            if (no > temp) {
                if (mCol_flag & 0x80) {
                    no = no - temp - 1;
                } else {
                    no = temp;
                    mCol_flag &= 0xbf;
                }
            }
            mCol_no = no;
            mCol_wait = mCol_flag & 0xf;
        }
        mRgba = (mRgba & 0xff000000) | (mpCol_tbl[mCol_no] & 0xffffff);
    }
    if (mFade_flag) {
        if (mFade_type == 0) {
            float * pSin = DAT_004232f0;
            float s = pSin[(short)mFade_angle & 0xfff];
            int base = mpData->alpha;
            ((unsigned char *)this)[0x23] = base + (unsigned char)(mFade_width * (0.5f * (1.0f + s)));
            mFade_angle = (mFade_angle + mpData->fade_spd) & 0xfff;
        } else {
            int a = ((unsigned char *)this)[0x23];
            int n;
            if (RAND_STEP() & 1) {
                n = a + ((unsigned char *)this)[0xac];
                if (((unsigned char *)this)[0xab] < n) {
                    n = ((unsigned char *)this)[0xab];
                }
            } else {
                n = a - ((unsigned char *)this)[0xac];
                if (n < ((unsigned char *)this)[0xaa]) {
                    n = ((unsigned char *)this)[0xaa];
                }
            }
            ((unsigned char *)this)[0x23] = n;
        }
    }
}

#endif
